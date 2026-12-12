# Code Signing Policy

## Status

ColorCop is preparing to use the SignPath Foundation
open-source code-signing program for official Windows releases.

The release workflow currently uses a SignPath test-signing
profile to validate the signing integration. Test signatures
are not publicly trusted and should not be considered
equivalent to production code signing.

Once production signing is available, releases will include
the following acknowledgment:

Free code signing provided by SignPath.io,
certificate by SignPath Foundation.

## Build Provenance

ColorCop releases are built from the public repository:
https://github.com/ColorCop/ColorCop

- Release builds are produced using GitHub Actions.
- Signing requests originate from the release workflow.
- GitHub artifact attestations provide build provenance.
- Signatures are verified as part of release validation.

## Signing Policy

- Only official ColorCop release artifacts are eligible
  for production signing.
- Signing requests must originate from the authorized
  repository and release workflow.
- Signing credentials and private keys are not stored
  in the repository.
- Test-signed artifacts are not represented as publicly
  trusted releases.
- Production signing must succeed before artifacts are
  published as officially signed releases.

## Artifact Scope

The intended signing scope includes:

- ColorCop.exe
- ColorCop installer

Third-party binaries are excluded from the signing scope.

## Maintenance

Changes to release workflows, signing configuration,
and build dependencies should be reviewed carefully.

Repository maintainers are responsible for controlling
access to release and signing infrastructure.
