"""bkdoc command line interface."""

import argparse
import json
import sys
from pathlib import Path

from bkdoc import apply, catalog, dedup, fetch, wayback

DEFAULT_CATALOG = Path("sources/catalog.yaml")
DEFAULT_TODO = Path("sources/reports/wayback-todo.txt")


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
    return p


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    return args.func(args)
