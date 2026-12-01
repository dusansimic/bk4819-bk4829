"""bkdoc command line interface."""

import argparse
import json
import sys
from pathlib import Path

from bkdoc import (
    apply,
    audit_copy,
    audit_sim,
    catalog,
    cite_check,
    dedup,
    fetch,
    golden,
    reg_index,
    sources_md,
    status_table,
    wayback,
)

DEFAULT_CATALOG = Path("sources/catalog.yaml")
DEFAULT_TODO = Path("sources/reports/wayback-todo.txt")
DOCS = Path("docs")


def _cmd_check(args: argparse.Namespace) -> int:
    data = catalog.load(args.catalog)
    errors = catalog.validate(data, strict=args.strict)
    if errors:
        for line in errors:
            print(line, file=sys.stderr)
        print(f"{len(errors)} error(s)", file=sys.stderr)
        return 1
    print(catalog.summarize(data))
    return 0


def _cmd_todo(args: argparse.Namespace) -> int:
    urls = wayback.todo_urls(catalog.load(args.catalog))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("".join(f"{u}\n" for u in urls), encoding="utf-8")
    print(f"wrote {len(urls)} URLs to {args.output}")
    return 0


def _cmd_import(args: argparse.Namespace) -> int:
    updated, unmatched = wayback.import_file(args.catalog, args.file)
    print(f"updated {updated} wayback field(s)")
    for u in unmatched:
        print(f"unmatched: {u}", file=sys.stderr)
    return 1 if unmatched else 0


def _cmd_apply(args: argparse.Namespace) -> int:
    code, lines = apply.run(args.catalog, args.patch, dry_run=args.dry_run)
    for line in lines:
        print(line, file=sys.stderr if code else sys.stdout)
    return code


def _cmd_fetch(args: argparse.Namespace) -> int:
    entries = catalog.load(args.catalog)
    ids = {i.strip() for i in args.ids.split(",") if i.strip()} if args.ids else None
    targets = [] if args.forks_only else fetch.select_targets(entries, ids, args.kind)
    if args.forks or args.forks_only:
        targets += fetch.fork_targets()
    rows = fetch.run(targets, jobs=args.jobs, refresh=args.refresh)
    summary = fetch.count_summary(rows)
    for kind, c in sorted(summary["by_kind"].items()):
        print(f"{kind}: ok={c['ok']} failed={c['failed']} (already cached={c['skipped']})")
    for cls, n in sorted(summary["failures"].items()):
        print(f"failure {cls}: {n}")
    print(f"total {len(rows)}; report: {fetch.CACHE / 'fetch-report.json'}")
    return 0


def _cmd_dedup(args: argparse.Namespace) -> int:
    res = dedup.run(args.catalog, jobs=args.jobs)
    print(json.dumps(res, indent=2, sort_keys=True))
    print(
        f"reports: {fetch.CACHE / 'dedup'}/ (summary.md, code.json, pdf.json, web.json, lineage.*)"
    )
    return 0


def _cmd_sources_md(args: argparse.Namespace) -> int:
    n = sources_md.write(catalog.load(args.catalog), args.output)
    print(f"wrote {n} entries to {args.output}")
    return 0


def _cmd_cite_check(args: argparse.Namespace) -> int:
    rep = cite_check.run(args.paths or [DOCS], catalog.load(args.catalog), args.index, Path.cwd())
    print(cite_check.format_report(rep))
    return 1 if rep.errors or (args.strict and rep.warnings) else 0


def _cmd_golden(args: argparse.Namespace) -> int:
    code, lines = golden.run(args.docs, args.output)
    for line in lines:
        print(line, file=sys.stderr if code else sys.stdout)
    return code


def _cmd_reg_index(args: argparse.Namespace) -> int:
    msgs, warnings = reg_index.run(args.docs)
    for m in msgs:
        print(m)
    for w in warnings:
        print(f"warning: {w}", file=sys.stderr)
    return 0


def _cmd_status_table(args: argparse.Namespace) -> int:
    table = status_table.render(catalog.load(args.catalog), args.docs)
    if not args.write:
        print(table, end="")
        return 0
    new = status_table.replace_block(args.write.read_text(encoding="utf-8"), table)
    if new is None:
        print(f"warning: status markers not found in {args.write}", file=sys.stderr)
        return 0
    args.write.write_text(new, encoding="utf-8")
    print(f"updated {args.write}")
    return 0


def _cmd_audit_similarity(args: argparse.Namespace) -> int:
    entries = catalog.load(args.catalog)
    refs = audit_sim.reference_files(args.reference)
    res = audit_sim.run(
        refs, entries, args.index, args.k, args.min_exact, args.min_structural, args.jobs
    )
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(audit_sim.format_report(res, args.top) + "\n", encoding="utf-8")
    code = res.code_hits()
    longest = max((r.length for r in code), default=0)
    print(
        f"{len(refs)} reference files vs {res.corpus_count} corpus files: "
        f"{len(code)} code run(s), {len(res.runs) - len(code)} data-table run(s), "
        f"longest code run {longest}; report: {args.output}"
    )
    return 1 if args.fail_on_code and code else 0


def _cmd_audit_copy(args: argparse.Namespace) -> int:
    rep = audit_copy.run(Path.cwd(), args.cache, args.index, args.trivial)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(audit_copy.format_report(rep) + "\n", encoding="utf-8")
    print(
        f"{rep.committed} committed files; {len(rep.matches)} identical to third-party, "
        f"{len(rep.binaries)} committed binary file(s); report: {args.output}"
    )
    return 1 if rep.matches or rep.binaries else 0


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(prog="bkdoc")
    p.add_argument("--catalog", type=Path, default=DEFAULT_CATALOG)
    sub = p.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("catalog-check", help="validate the catalog")
    c.add_argument("--strict", action="store_true")
    c.set_defaults(func=_cmd_check)
    t = sub.add_parser("wayback-todo", help="write list of URLs to archive")
    t.add_argument("--output", type=Path, default=DEFAULT_TODO)
    t.set_defaults(func=_cmd_todo)
    i = sub.add_parser("wayback-import", help="import archived URLs into the catalog")
    i.add_argument("file", type=Path)
    i.set_defaults(func=_cmd_import)
    a = sub.add_parser("catalog-apply", help="apply a YAML patch to the catalog")
    a.add_argument("patch", type=Path)
    a.add_argument("--dry-run", action="store_true")
    a.set_defaults(func=_cmd_apply)
    f = sub.add_parser("cache-fetch", help="fetch sources into .cache/ (untrusted data)")
    f.add_argument("--ids", help="comma-separated catalog ids")
    f.add_argument("--kind", choices=sorted(catalog.KINDS))
    f.add_argument("--forks", action="store_true", help="also fetch fork-candidates.yaml")
    f.add_argument("--forks-only", action="store_true", help="only fetch fork candidates")
    f.add_argument("--refresh", action="store_true", help="re-fetch even if cached")
    f.add_argument("--jobs", type=int, default=None, help="parallelism (capped at cpu_count-2)")
    f.set_defaults(func=_cmd_fetch)
    d = sub.add_parser("dedup", help="write dedup evidence reports to .cache/dedup/")
    d.add_argument("--jobs", type=int, default=None, help="parallelism (capped at cpu_count-2)")
    d.set_defaults(func=_cmd_dedup)
    sm = sub.add_parser("sources-md", help="render docs/sources.md from the catalog")
    sm.add_argument("--output", type=Path, default=DOCS / "sources.md")
    sm.set_defaults(func=_cmd_sources_md)
    cc = sub.add_parser("cite-check", help="check citations in docs/")
    cc.add_argument("--strict", action="store_true", help="warnings fail too")
    cc.add_argument("--index", type=Path, default=Path(".cache/index.tsv"))
    cc.add_argument("paths", nargs="*", type=Path)
    cc.set_defaults(func=_cmd_cite_check)
    g = sub.add_parser("golden", help="collect golden vectors into reference/tests/golden/")
    g.add_argument("--docs", type=Path, default=DOCS)
    g.add_argument("--output", type=Path, default=Path("reference/tests/golden"))
    g.set_defaults(func=_cmd_golden)
    ri = sub.add_parser("reg-index", help="write register index pages")
    ri.add_argument("--docs", type=Path, default=DOCS)
    ri.set_defaults(func=_cmd_reg_index)
    st = sub.add_parser("status-table", help="print (or write) the README status table")
    st.add_argument("--docs", type=Path, default=DOCS)
    st.add_argument("--write", type=Path, help="replace the block between status markers")
    st.set_defaults(func=_cmd_status_table)
    au = sub.add_parser("audit-similarity", help="clean-room similarity audit of reference/")
    au.add_argument("--reference", type=Path, default=Path("reference"))
    au.add_argument("--index", type=Path, default=Path(".cache/index.tsv"))
    au.add_argument("--output", type=Path, default=Path("sources/reports/clean-room-audit.md"))
    au.add_argument("-k", type=int, default=25, help="k-gram size in tokens")
    au.add_argument("--min-exact", "--min", dest="min_exact", type=int, default=40)
    au.add_argument("--min-structural", type=int, default=60)
    au.add_argument("--top", type=int, default=5, help="runs listed per reference file")
    au.add_argument("--jobs", type=int, default=None, help="parallelism (capped at cpu_count-2)")
    au.add_argument("--fail-on-code", action="store_true", help="exit 1 on any code run")
    au.set_defaults(func=_cmd_audit_similarity)
    ac = sub.add_parser("audit-copy", help="check no third-party file is committed")
    ac.add_argument("--cache", type=Path, default=Path(".cache"))
    ac.add_argument("--index", type=Path, default=Path(".cache/index.tsv"))
    ac.add_argument("--output", type=Path, default=Path("sources/reports/copy-audit.md"))
    ac.add_argument(
        "--trivial",
        type=int,
        default=audit_copy.TRIVIAL_BYTES,
        help="ignore text files smaller than this many bytes",
    )
    ac.set_defaults(func=_cmd_audit_copy)
    return p


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    return args.func(args)
