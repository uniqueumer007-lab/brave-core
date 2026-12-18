# TASKS - Custom Brave (brave-core fork)
## Goal
Customized Brave for Windows x64. Build later on a build machine.
## Paths
- Repo: D:\brave-src\brave-core (branch custom/main, fork uniqueumer007-lab)
- Template WebUI: browser/ui/webui/ads_internals
## Rules
- Do not modify existing Brave features unless clearly better.
- New features go in new folders/files; minimal hooks in existing code.
- No paid service or signup without approval. PowerShell only.
- Split view 3/4 panels needs Chromium patches: deferred.
## Progress
- [ ] Phase 1: new WebUI page skeleton (copy ads_internals pattern)
- [ ] Phase 2: workspaces and tab tools
- [ ] Phase 3: snippets and text tools
- [ ] Phase 4: download organizer
- [ ] Phase 5: Daraz claim center
- [ ] Phase 6: AI assistant hooks (do not touch ai_chat)
- [ ] Phase 7: build on build machine, Windows x64 installer
## Notes
- Sparse dirs: docs patches chromium_src browser/ui components/sidebar
- Phase 1 IN PROGRESS: toolkit webui files and 4 hooks added, compile unverified (no build machine)
- Phase 3 IN PROGRESS: toolkit text tools (JS tested with node), compile unverified
- Phase 5 IN PROGRESS: Daraz claim center page (JS tested with node), compile unverified
