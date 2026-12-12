# mle-titles API pages

This branch holds the GitHub Pages site of the mle-titles example titles: an HTML reference and Unix manual pages of the Linux sources of each title, and a front page to choose between them. Don't edit the generated files. To generate them again, with a checkout of the `master` branch:

```sh
doxygen/generate.sh /path/to/mle-titles
```

The front page is `doxygen/index.html`, the overviews are `doxygen/<title>.md`, and the sources of each title are listed in `doxygen/<title>.cfg`. The pages were generated with Doxygen 1.9.8.
