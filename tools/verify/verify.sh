#!/bin/bash
# the one entry point for checking the world; see .claude/skills/verify/SKILL.md
exec python3 -I "$(dirname "$0")/verify.py" "$@"
