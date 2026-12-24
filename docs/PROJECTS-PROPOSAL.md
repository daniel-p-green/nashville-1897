# Moving Nashville to Claude Code Projects: a proposal

**Status: waiting for Daniel's review. Nothing has been moved, uploaded or changed.** Facts are from the Claude Code documentation as read on 23 December 2026; the feature is in public beta, so check again before acting.

## The short answer

**Finish Nashville where it is, with a Project alongside it for planning and light work. Start the next world in Projects from day one.** The part of this project that matters most, looking at real pictures drawn by a real graphics card, still has to happen on this Mac.

## What a Project is

One coordinating conversation that starts a "thread" for each task and hears back from it. It is what this session has been doing by hand. Threads normally run in the cloud, each on its own branch. A thread can instead run on this Mac through Remote Control, and one Project can mix the two. It is offered on Max in a gradual rollout, so it may not be switched on for this account yet.

## What can come across

| What we have | Can it move? | What happens to it |
|---|---|---|
| Local conversations | Partly | "Move to project" copies the messages, title and folder path. It does **not** copy tool results or files, and it archives the original. |
| Working copies under `threads/` | No | They stay on this Mac. A cloud thread starts from a pushed branch instead. |
| Branches and pull requests | Yes | Through GitHub, once the Claude GitHub app is allowed on the private repository. |
| `CLAUDE.md` and `.claude/skills/verify` | Yes | Read from the repository by every thread. This is why the principles now live there. |
| This session's private memory | No | A Project has its own. The facts worth keeping go into its instructions (16,000 characters at most). |
| Research folder | It should not | Any upload is a copy on Anthropic's servers. Leave it here and use it only from threads that run on this Mac. |
| Checkpoints, captures, films, baked light | No | They are outside git. They stay here. |

## The one hard limit

Cloud machines are Linux with 4 processors, 16 GB of memory and 30 GB of disk. The documentation offers no graphics card and no Mac. So in the cloud:

- **Works:** history and writing, map and place data, the page's text and layout, code review, and the plan and core tests, once the C++ and WebAssembly tools are installed by a setup script.
- **Does not count as evidence:** pictures, films, frame rates and memory. These need a thread on this Mac, with the Mac awake and the app open.
- **Unproven:** whether our native build works on Linux at all. It uses Apple's OpenGL and Homebrew's SDL.

## How it would be done, if approved

1. Every branch combined, verified and pushed. A clean copy from GitHub builds here with the same world fingerprint.
2. Two backups made and checked: the Research folder and the checkpoints, to a place Daniel chooses. They exist only on this Mac today, whichever way this goes.
3. Daniel creates the Project, allows the GitHub app on this one repository, and connects the local folder. These are account permissions, so they are Daniel's to give.
4. Put the instructions in: what `CLAUDE.md` says, plus "pictures and speed are checked only on the Mac".
5. One trial: a cloud thread corrects some place text; a Mac thread runs `verify`. Compare with a run made here.
6. Only if that is as good, new work starts there. Old conversations stay where they are. Nothing is deleted.

To go back: stop using the Project. The repository, the folder and these sessions are untouched.

## The next world, from day one

- A new private repository that begins with `CLAUDE.md`, the principles, the verify skill, goals and a small first scene, before any building is modelled.
- Research kept in a local folder with a list in git of every source, its rights and its fingerprint, but not the files themselves.
- The engine split from Nashville's content, so the second world does not copy the first. This is the largest piece of preparation and worth doing whatever we decide about Projects.
- One graphics thread on the Mac at a time; research, writing and page work in the cloud, side by side. That also takes load off this Mac, which has been the main brake on this project.
- A 30-second film at every milestone from the first week.

## What Daniel would decide

1. Whether the private repository may be read by cloud threads.
2. Whether any research images may ever be uploaded. The recommendation is no.
3. Where the backup of Research and the checkpoints should go.

## Not documented, so not promised

How long Project files and memory are kept, graphics hardware in the cloud, Mac cloud machines, and a limit on repositories.

Sources: [Projects](https://code.claude.com/docs/en/claude-projects.md), [Remote Control](https://code.claude.com/docs/en/remote-control.md), [cloud sessions](https://code.claude.com/docs/en/claude-code-on-the-web.md), [cloud environments](https://code.claude.com/docs/en/cloud-environments.md), [data usage](https://code.claude.com/docs/en/data-usage.md).
