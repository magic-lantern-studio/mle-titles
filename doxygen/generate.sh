#!/bin/sh
# Generate the API pages of the gh-pages branch from the sources.
#
#   doxygen/generate.sh <directory of a checkout of the master branch>
#
# Everything on this branch but doxygen/, README.md and .nojekyll is generated,
# and is replaced.
set -eu

src=$(cd "${1:?usage: generate.sh <checkout of the master branch>}" && pwd)
root=$(cd "$(dirname "$0")/.." && pwd)

[ -d "$src/Titles/null/linux/null/src" ] || { echo "No sources in $src." >&2; exit 1; }
[ -f "$root/doxygen/Doxyfile" ] || { echo "No Doxyfile in $root/doxygen." >&2; exit 1; }

cd "$root"
find . -mindepth 1 -maxdepth 1 \
    ! -name .git ! -name .nojekyll ! -name README.md ! -name doxygen -exec rm -rf {} +

for title in null helloWorld helloCube mtea testTitle; do
    mkdir "$title"
    cat doxygen/Doxyfile "doxygen/$title.cfg" | TITLES_SRC="$src/Titles" doxygen -
    # Doxygen writes the font \fC, which groff cannot select for a terminal.
    find "$title/man/man3" -type f -exec sed -i 's/\\fC/\\fR/g' {} +
    # Doxygen names the page of a directory after its full path on this system.
    rm -f "$title"/man/man3/_[!_]*_.3
    tar --owner=0 --group=0 --numeric-owner --sort=name \
        -czf "$title/titles-$title-man-pages.tar.gz" -C "$title/man" man3
done
cp doxygen/index.html index.html
