#!/bin/bash

CHILD_PID=$(pgrep -x child)

if [ -z "$CHILD_PID" ]; then
    echo "Child process not found! Exiting."
    exit 1
fi

echo "Sending SIGTSTP to child process (PID: $CHILD_PID) every 3 seconds..."

for i in {1..5}
do
    echo "Sending SIGTSTP to $CHILD_PID"
    kill -SIGTSTP $CHILD_PID
    sleep 3
done

echo "Done sending signals. Now sending SIGTERM to child."
kill -SIGTERM $CHILD_PID
