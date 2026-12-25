# PadManiacs - project rules

## [OQS] rule (MUST survive compaction)

1. Whenever the user's message contains the literal token `[OQS]`, you MUST use
   OpenCode's Questions tool (`question`) to gather more information about the
   specific topic before doing work on that topic.
2. This rule set MUST survive compaction. If the conversation has been
   compacted, re-read this file before responding.
3. You may type `[OQS]` yourself when you need more information. Doing so
   triggers the same requirement: use the Questions tool before proceeding.
4. When `[OQS]` is used (by the user or by you), ask focused, topic-specific
   questions, not generic confirmation questions.

## Build rule (MUST survive compaction)

- ONLY THE USER runs `./build.sh` (or any rebuild command). Agents MUST NEVER
  run `./build.sh`, `bash build.sh`, or any equivalent build/rebuild command.
- Agents may only tell the user that a rebuild is needed. The user rebuilds.
- Violating this rule is grounds for the agent to be shut down/replaced.

## Testing rule (MUST survive compaction)

- The user performs all testing. Do not run test suites, integration tests,
  simulations, servers, or clients.
- Only run minimal syntax/parse checks (for example `node --check`). Do not
  run `npm test` unless the user asks.
- Write code that should work, then tell the user exactly what to test.

## Editing rule (MUST survive compaction)

- Always use OpenCode's Write, Read and Edit tools for file reading and editing. Do not use shell commands (cat, sed, python scripts, etc.) to read or modify files.

## Commit rule (MUST survive compaction)

- Do not commit changes unless user asks.
- Commits made entirely with help of AI are marked with an asterisk. For example: "Minor fixes *"
- When committing, stage and include all current changes in the worktree, even if unrelated to the commit message/request, unless the user explicitly says otherwise.

## KISS & DRY rule (MUST survive compaction)

- KISS: Keep It Simple. Prefer the simplest solution that meets the requirement.
- DRY: Don't Repeat Yourself. Reuse/abstract shared logic instead of duplicating it, when it keeps code clear.

## AGENTS compliance rule (MUST survive compaction)

- Before every task, re-read and follow all rules in this AGENTS.md file, even if the task seems small or routine.

## No parallel sub-agents rule (MUST survive compaction)

- Do not launch parallel sub-agent/Task calls. Continue the work sequentially in the main session.

## Pace rule (MUST survive compaction)

- Do not focus on working fast if it leaves things unfinished. Complete each file fully (parse-check it, keep comments/field order identical to C) before moving to the next file. A correct, complete file is better than several broken ones.
