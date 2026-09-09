#!/bin/bash

source .env

curl https://adventofcode.com/2026/day/$1/input -H "Cookie: session=$SESSION_ID" > input.txt