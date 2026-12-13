# Apache Xerces-C++

Apache Xerces-C++ is a validating XML parser library for C++. It supports
validation against DTDs and XML Schema, tree-based access through DOM, and
event-driven parsing through SAX and SAX2.

## Getting started

- Visit the [project website](https://xerces.apache.org/xerces-c/) for an
  overview and [downloads](https://xerces.apache.org/xerces-c/download.html)
  of released versions.
- Read the [programming guide](https://xerces.apache.org/xerces-c/program-3.html)
  for help choosing a parser API. The [samples](samples/src) include
  [DOMCount](samples/src/DOMCount) and [SAX2Count](samples/src/SAX2Count),
  which show how to parse and validate an XML file.

## Build and test

For a CMake build, you need a C++ compiler and CMake 3.12 or later. From the
root of the source tree, run the following commands with a single-configuration
generator such as Unix Makefiles or Ninja.

```sh
mkdir -p build
cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

For a multi-configuration generator such as Visual Studio, pass
`--config Release` to the build command and `-C Release` to `ctest`.
See the [build instructions](https://xerces.apache.org/xerces-c/build-3.html)
for installation, build options, and the Autotools workflow.

## Contributing and support

Development takes place on the [`xerces-3.3` branch](https://github.com/apache/xerces-c/tree/xerces-3.3).
Open pull requests against that branch. Report bugs in the
[Xerces-C++ issue tracker](https://issues.apache.org/jira/projects/XERCESC)
and ask questions on the [project mailing lists](https://xerces.apache.org/xerces-c/mailing-lists.html).
Follow the [project security policy](https://xerces.apache.org/xerces-c/secadv.html)
to report a potential vulnerability.

## License

Apache Xerces-C++ is licensed under the [Apache License, Version 2.0](LICENSE).
See [NOTICE](NOTICE) for attribution.
