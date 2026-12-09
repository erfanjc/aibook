#!/usr/bin/env bash

# Simple Bash login example.
USERNAME="admin"
PASSWORD="password"

read -rp "Username: " entered_username
read -rsp "Password: " entered_password
printf '\n'

if [[ "$entered_username" == "$USERNAME" && "$entered_password" == "$PASSWORD" ]]; then
    echo "Login successful. Welcome, $USERNAME!"
else
    echo "Login failed: incorrect username or password." >&2
    exit 1
fi
