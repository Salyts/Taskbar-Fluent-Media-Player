# Developer notes

For Salyts and GR0UD. Nothing here is for people using the mod.

| File | What it's for |
| --- | --- |
| [FUTURE.md](FUTURE.md) | What's next, Windhawk 2.0 notes and the checklist to run before a release |
| [request-checklist.md](request-checklist.md) | Everything people have asked for on GitHub, and whether it's done |
| [issue-replies.md](issue-replies.md) | Paste-ready replies for open GitHub issues |
| [windhawk-pr.md](windhawk-pr.md) | How to send an update to the Windhawk market, with the text for 1.7.1 |
| [review-reply.md](review-reply.md) | Reply to the AI review on the 1.7.0 pull request |
| `chk.sh` | Compile check with Windhawk's own compiler: `sh dev/chk.sh <full path to the mod> syntax\|full` |
| `tests/` | The tests: `python dev/tests/run.py` builds and runs them all (about 2 minutes; needs Windhawk, Python and PyYAML), or name some, like `run.py lyrics looks` |
| `windhawk_pch.h` | Precompiled header for faster editor checks |

The changelog for users is [CHANGELOG.md](../CHANGELOG.md) in the repo root.
