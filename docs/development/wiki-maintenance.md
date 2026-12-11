# Wiki maintenance

The public [BettaByte wiki](https://github.com/tsc221645/BettaByte/wiki) is a
separate GitHub Git repository. Its maintained Markdown sources live in
`docs/wiki/`; source changes in the main repository do not publish wiki updates
automatically. GitHub wiki edits publish directly, without a main-repository PR.

## Edit and validate

Edit the relevant files under `docs/wiki/`. Keep `_Sidebar.md` and `Home.md` in sync
when adding pages. Links between wiki pages use their filename without `.md`,
such as `[Installation](Installation)`. Images use the curated gallery in `main`.

Validate internal links without making any remote changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\publish-wiki.ps1
```

## Publish

Authenticate with `gh auth login`, configure Git's author name/email, and ensure
you have write access to the wiki. For a new wiki, save its first Home page in
GitHub's browser interface before cloning. See
[GitHub's wiki documentation](https://docs.github.com/en/communities/documenting-your-project-with-wikis/adding-or-editing-wiki-pages).

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\publish-wiki.ps1 -Publish
```

The script clones or fast-forwards `build/wiki`, copies the maintained pages,
commits changes using your configured Git identity, and pushes its current wiki
branch. It refuses a dirty or unexpected checkout and does not delete other pages.
An unchanged publication creates no commit. It does not commit or push the main
BettaByte repository. Keep generated wiki checkouts under ignored `build/`.

Before publishing, incorporate any online edits to maintained pages into their
local sources; those pages will otherwise be replaced by the local version.
Wiki history remains available for review and rollback.

Project implementation status and phase progress belong in
`Project-Status-and-Roadmap.md`. Refresh its review date, published-release
availability, completed validation and remaining acceptance checks as work lands.
Keep user-facing guidance aligned with merged code, and do not claim a binary
release or host integration has been verified until that has happened.
