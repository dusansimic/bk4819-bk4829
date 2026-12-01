"""bkdoc command line interface."""

import argparse
import sys
from pathlib import Path

from bkdoc import catalog, wayback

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
    return p


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    return args.func(args)
