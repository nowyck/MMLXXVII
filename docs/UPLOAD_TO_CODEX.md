# How to upload this project to Codex

## Option 1: Codex web / Codex app with GitHub
1. Create a new GitHub repository.
2. Upload this folder to the repository.
3. Open Codex web or the Codex app and connect GitHub.
4. Open the repository in Codex.
5. Start with the prompt in `prompts/01-finish-wgc-capture.md`.

Official references:
- Codex web lets you connect GitHub so Codex can work with your repositories and create pull requests. citeturn693519search2
- The Codex app is available on Windows and works across projects with built-in Git functionality. citeturn693519search9turn693519search16

## Option 2: Codex CLI locally
1. Install the CLI: `npm i -g @openai/codex`.
2. Open a terminal in this repo.
3. Run `codex`.
4. Paste the prompt from `prompts/01-finish-wgc-capture.md`.

Official references:
- Codex CLI can read, change, and run code in the current directory on Windows, macOS, and Linux. citeturn693519search1turn693519search16
- Codex project-specific settings can live in `.codex/config.toml`. citeturn693519search10
