# Linux Systems Labs
C systems-programming exercises on Linux, from basic I/O to process coordination and multithreaded request handling.

| Directory | Focus |
| --- | --- |
| [M3](M3) | Compare static and dynamic builds of a small C program. |
| [M4lab](M4lab) | Input handling and unit tests with cmocka. |
| [M5](M5) | Read operating-system information. |
| [M8lab](M8lab) | Coordinate parent and child processes with signals. |
| [M9-version1](M9-version1) | Request queues and thread pools. |
| [Final](Final) | HTTP proxy coursework and local target server. |

## Build the process lab
```sh
make -B -C M8lab
```
Use Linux, GCC and Make. The [booksrc](booksrc) directory contains third-party companion examples with a [separate MIT license](booksrc/LICENSE).
