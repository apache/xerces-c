# Contributing to Apache Xerces-C++

Development takes place on `xerces-3.3`. Base your changes on that branch
and select it as the base branch when opening a pull request.

## Find or report an issue

Search the [XERCESC project in Apache Jira](https://issues.apache.org/jira/projects/XERCESC)
for existing reports and proposed work. For a new bug report, include the Xerces-C++
version or commit, platform, compiler, build options, and a small example that
shows the expected and actual behavior. Use the [project mailing lists](https://xerces.apache.org/xerces-c/mailing-lists.html)
for usage questions or to discuss larger changes.

Follow the [Xerces-C++ security reporting policy](https://xerces.apache.org/xerces-c/secadv.html)
for potential vulnerabilities.

## Check out, build, and test

Clone the upstream repository and create a topic branch from `xerces-3.3`.

```sh
git clone --branch xerces-3.3 https://github.com/apache/xerces-c.git
cd xerces-c
git checkout -b my-change
```

Use a C++ compiler and CMake 3.12 or later. With a single-configuration
generator such as Unix Makefiles or Ninja, build from a separate directory.

```sh
mkdir -p build
cd build
cmake ..
cmake --build .
ctest --output-on-failure
cd ..
```

With a multi-configuration generator such as Visual Studio, add
`--config Release` to the build command and `-C Release` to `ctest`.
See the [build instructions](https://xerces.apache.org/xerces-c/build-3.html)
for dependencies, build options, and the Autotools workflow.

## Submit a pull request

1. Follow the style of the code you change. Keep the patch focused and preserve
   source and binary compatibility within the 3.3 series. For bug fixes, add a
   regression test where practical and confirm it fails before the fix and
   passes afterward.
2. Review your diff and commit the change. If you have write access to the
   upstream repository, push your topic branch with `git push -u origin my-change`.
   Otherwise, create a GitHub fork and push the branch there, replacing
   `YOUR-USERNAME` with your GitHub username.

   ```sh
   git remote add fork https://github.com/YOUR-USERNAME/xerces-c.git
   git push -u fork my-change
   ```

3. Open a pull request against [`apache/xerces-c`](https://github.com/apache/xerces-c/pulls).
   Select `xerces-3.3` as the base and your topic branch as the compare branch.
   Describe what changed and why, link the related Jira issue if there is one,
   and list the tests you ran.
4. Check the CI results and push any review fixes to the same topic branch.

You can also attach a patch to the related Jira issue.
