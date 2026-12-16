#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
if ! command -v tectonic >/dev/null 2>&1; then
    printf 'Tectonic is required to build the report. Install it, then rerun this script.\n' >&2
    exit 1
fi
mkdir -p build/report
(cd docs && tectonic --keep-logs --keep-intermediates --outdir ../build/report historical-report.tex)
cp build/report/historical-report.pdf docs/historical-report.pdf
printf 'Wrote docs/historical-report.pdf\n'
