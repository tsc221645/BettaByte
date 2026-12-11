# Security Policy

## Supported versions

BettaByte is pre-1.0 software. Security fixes target the latest published release
and current `main`; older releases do not have separate maintenance branches.
If no binary release is available, use the latest reviewed `main` build.

## Reporting a vulnerability

Do not publish exploit details, credentials, or personal information in an issue.
Use **Security → Advisories → Report a vulnerability** on this repository:
https://github.com/tsc221645/BettaByte/security/advisories/new.

That channel requires GitHub private vulnerability reporting to be enabled. If
the button is unavailable, open a minimal issue requesting a private contact
method, without describing the vulnerability, and wait for a private channel
before sending details. No public email address is currently designated for reports.

Include affected versions, operating system, reproduction steps, likely impact,
and a minimal proof of concept when appropriate. Use synthetic data. The volunteer
maintainer will investigate and coordinate a fix and disclosure with the reporter;
there is no guaranteed response deadline or paid bounty program.

## Scope and safe handling

Relevant issues include unsafe configuration parsing, arbitrary file writes beyond
the documented user-selected import/export paths, installer/update integrity,
and exploitable dependency or native-code defects. Test only systems and files
you own or have permission to use. Ordinary rendering and behavior bugs belong
in the bug-report template.

Download binaries only from the project's announced release channels. Preserve
your settings before upgrading, and attach sanitized logs when reporting problems.
