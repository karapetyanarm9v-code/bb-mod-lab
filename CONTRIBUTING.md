# Contributing

We welcome reproducible bug reports, documentation fixes and compatibility-test improvements.

1. Run `node test.cjs` with Node.js 22+ before submitting changes.
2. Provide an original minimal test fixture. Do not redistribute proprietary game files, unrelated mods, credentials, or personal crash logs.
3. Describe observed vs expected behavior. Distinguish Squirrel syntax checks, simulated unit tests, and an actual in-game test.
4. For archive-parser changes, include tests for malformed input and size limits. The application must keep user archives local and keep code execution confined to the worker.

Contributions to the original project are under the MIT license. Third-party resources retain their existing terms.
