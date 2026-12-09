# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this header file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

"""Report the line coverage of the sources of the titles and parts.

usage: coverageReport.py <directory>...

The directories are searched for the gcov data (.gcda files) that the titles,
the parts and the tests wrote when they ran. A source that is compiled into
several programs is reported once: a line is covered when any of them ran it.
Only the sources of Titles are reported, and not those of the tests, nor the
sources that the mastering tools generate. Nothing fails on the numbers.
"""

import gzip
import json
import os
import subprocess
import sys
import tempfile


def collect(directories):
    """The lines of each source: its line numbers and the highest count of each."""
    sources = {}
    for directory in directories:
        # gcov runs in another directory: the paths must not be relative.
        for path, _, names in os.walk(os.path.abspath(directory)):
            for name in names:
                if name.endswith(".gcda"):
                    add(sources, path, name)
    return sources


def add(sources, path, name):
    """Add the lines of the sources of one gcov data file."""
    # A report is named after the source file: one directory for each data file.
    with tempfile.TemporaryDirectory() as work:
        subprocess.run(["gcov", "--json-format", "-o", path, os.path.join(path, name)],
                       cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for report_name in os.listdir(work):
            if not report_name.endswith(".gcov.json.gz"):
                continue
            with gzip.open(os.path.join(work, report_name), "rt") as report:
                data = json.load(report)
            for file in data["files"]:
                source = os.path.normpath(os.path.join(data.get("current_working_directory", ""), file["file"]))
                if "/Titles/" not in source or "/Titles/test/linux/titleTest/" in source or \
                   "/gen/" in source or "/CMakeFiles/" in source:
                    continue
                lines = sources.setdefault(source, {})
                for line in file["lines"]:
                    lines[line["line_number"]] = max(lines.get(line["line_number"], 0), line["count"])


def main(directories):
    sources = collect(directories)
    total = covered = 0
    print("%-72s %8s %6s" % ("Source", "Lines", "Run"))
    for source in sorted(sources):
        lines = sources[source]
        run = sum(1 for count in lines.values() if count > 0)
        total += len(lines)
        covered += run
        print("%-72s %8d %5.1f%%" % (source[source.index("/Titles/") + 1:], len(lines), 100.0 * run / len(lines)))
    if total:
        print("%-72s %8d %5.1f%%" % ("Total", total, 100.0 * covered / total))


if __name__ == "__main__":
    main(sys.argv[1:])
