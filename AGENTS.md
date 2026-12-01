# Contributor and release instructions

## Author support

- All mods and plugins are free and must remain free. Patreon is exclusively voluntary financial support.
- Use the exact URL https://www.patreon.com/cw/ingword. Preserve the /cw/ prefix.
- Do not promise exclusive content, paid features, early access or subscriber benefits.
- Preserve existing funding providers. Avoid duplicate badges and support sections.

## Publishing releases

The repository currently has no release-description generator or release-publishing workflow. build.ps1 compiles and tests the plugin; it does not publish releases.

When creating or editing a GitHub release, append the following block once, at the end of its description. If the heading already exists, update that section instead of adding a duplicate. Preserve all unrelated release notes and assets. Documentation-only support changes must not change the plugin version or create a release.

### ☕ Support My Work

All my plugins are free and always will be. If you'd like to support future updates and new projects, you can [buy me a coffee on Patreon](https://www.patreon.com/cw/ingword).

No paywalls. Just coffee, code, and trucks. 🚛

If release automation or templates are introduced later, include this footer in the generated release description as well.
