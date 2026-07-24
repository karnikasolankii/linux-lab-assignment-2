# Process Creation, Waiting and Signal Handling

The `fork()` system call creates child processes from the parent process. Each child executes independently.

The parent process uses `waitpid()` to monitor child execution and collect their exit status after they finish. This prevents zombie processes because terminated child processes are immediately reaped.

Signals provide communication between processes. The parent first sends `SIGTERM` to request graceful termination. If the child process does not respond, the parent sends `SIGKILL`, which forcefully terminates the process.

The combination of `fork()`, `waitpid()`, and signals ensures proper process creation, monitoring, termination, and cleanup without leaving zombie processes.