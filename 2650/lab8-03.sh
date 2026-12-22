#!/bin/bash

calc() {
  num=$1
  factorial=1
  for (( i=1; i<=num; i++ )); do
    factorial=$((factorial * i))
  done
  echo "$num! = $factorial"
}

if [[ -z $1 ]]; then
  cat <<EOF
Script did not receive cmd-line input
Enter a number:
EOF
  read number
  calc $number
else
  calc $1
fi
