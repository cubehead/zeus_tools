# Changelog

All notable user-visible changes will be documented here. This project follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and intends to use
semantic versioning after the first stable release.

## [Unreleased]

## [1.1.0] - 2026-12-16

### Changed

- Regex search now uses PCRE2 10.50 with Unicode matching, cancellation
  checks and bounded matching resources. Long results have a draggable
  horizontal scrollbar and character-based navigation.
- **CSV compatibility:** table exports and CLI CSV results now use comma-separated
  records with quoted fields instead of flattened TSV. Whole-table clipboard
  copy remains TSV. A digest of the table result uses the exported CSV bytes.
- Text and CSV search retain the first 10,000 matches and show a plus sign
  when more exist. Use Shift+Left/Right in a focused text result to pan.
- Updated pugixml to 1.16 and toml++ to 3.5.1. HMAC keys now use EUI's password
  field, with copying, cutting and edit history disabled.
- Base64 PNG/JPEG previews now decode directly from the same bytes used for
  export, without rebuilding a Data URL or passing it through each redraw.
- Upgraded EUI-NEO from 0.5.3 to 0.6.7 and migrated keyboard input to separate
  key/text events, using native focus navigation and activation.

### Fixed

- Preserve whitespace-only XML content and character references during
  formatting. Reject unknown entities and text outside the root without
  treating declaration-like text in comments or CDATA as declarations.
- Reject inconsistent table widths, stray quotes and duplicate JSON fields
  that would overwrite CSV cells. Quote alternative delimiters on export so
  single-column tables can be reopened without splitting their values.
- Preserve embedded tabs, quotes and newlines in CSV files, and allow one-column
  JSON conversions. JSON conversions to YAML, XML, TOML and CSV now accept
  escaped UTF-16 surrogate pairs without decoding literal backslashes twice.
- Reject duplicate XML attributes and excessive nesting. Bound JSON/XML
  formatted output and CSV cell counts. Search can reveal long-line matches
  beyond the old 16 KiB prefix without splitting UTF-8 characters.
- Use Unicode file paths on Windows and replace the export destination only
  after the new file has been written and closed successfully.
- Editing the input retires the previous result immediately: copy, export and
  search no longer act on hidden data. Late analysis or image callbacks cannot
  replace a newer result or an explicitly requested digest.
- Return during IME composition no longer also inserts a newline in the editor
  or submits a single-line field.
- Context actions now follow the selected input type: forcing JSON for an
  integer shows JSON actions instead of numeric conversion actions.
- Repaint the full retained cache after state-driven composition to avoid
  stale regions when changing themes, input types or overlays.
- Explicitly consume EUI's one-shot initial-window callback to prevent repeated
  window activation on macOS; preserve Zeus icons without duplicate Windows
  resource entries and exclude framework demo assets from packaging.

### Added

- The result panel shows a skeleton while processing. PNG/JPEG Data URL
  previews load in the background; the summary remains available even if the
  image cannot be displayed.
- Unix timestamp inspection supports zero, negative values, microseconds and
  nanoseconds, explicit s/ms/us/ns suffixes, and local timezone information.
  Ambiguous lengths require a unit; subsecond precision is preserved.
- Integer conversion between decimal, prefixed binary and hexadecimal, plus
  explicit 16/32/64-bit byte reversal. Whole integers are detected as Number,
  with inline grouped conversion buttons and fewer unrelated text actions;
  overflow is rejected instead of truncating values.

## [1.0.0] - 2026-09-07

### Fixed

- Prevented dismissed dropdowns and other overlays from reappearing as stale
  rectangles on macOS by conservatively synchronizing the OpenGL backbuffer
  from EUI-NEO's retained render cache before presentation.
- Made the JSON, CSV and application pipeline benchmarks generate exact target
  byte sizes, so the 10 MiB boundary exercises the supported limit instead of
  accidentally entering the oversized-input path.
- Preserved full-document undo and redo history while editing paged large input,
  including replacements whose selection crosses page boundaries.
- Tightened MongoDB `NumberDecimal`/`Decimal128` validation to the Decimal128
  precision and exponent limits, and validated `ISODate` calendar, clock and
  timezone fields before conversion.
- Restored MSVC test compilation and made the successful PowerShell repository
  check return an explicit zero process exit code.

### Added

- Added native macOS accessibility semantics for the canvas UI. Input and
  search fields now share focus with EUI's real text editors; buttons and
  pop-up controls expose native actions; formatted text and CSV results expose
  localized read-only values. AX value updates no longer announce a full
  layout rebuild, preserving screen-reader navigation during live formatting.
- Added a native Windows MSVC Release validation preset using the Visual Studio
  generator, including the desktop app, CLI, tests and portable package.
- Added boundary-aware selection continuation for the 16 KiB large-input
  editor pages. Copy, cut, replacement and select-all now operate on the full
  global selection instead of only the visible page.
- Added cyclic Tab/Shift+Tab focus traversal, visible focus outlines and
  Enter/Space button activation. CSV result cells also support arrow-key
  navigation and keyboard copy; read-only text results support arrow,
  Home/End and Space/Shift+Space scrolling. Structured results use Left/Right
  to collapse or expand the first foldable node in the current viewport.
  Dropdowns now enter the focus order; Enter/Space opens them, Escape closes
  them, and arrow/Home/End keys navigate their options.
- Reset the editable input viewport to the beginning when a file is opened,
  instead of leaving the cursor and vertical scroll at the end of the document.
- Added conservative MongoDB Shell/BSON detection and a manual `mongodb` input
  override. Whitelisted `NumberInt`, `NumberLong`, `NumberDecimal`/`Decimal128`,
  `ObjectId` and `ISODate` constructors are converted to type-preserving
  MongoDB Extended JSON without executing JavaScript.
- Accepted common MongoDB Shell single-quoted constructor strings and direct
  integer literals for `NumberInt`/`NumberLong`, while rejecting expressions.
- Added current `mongosh` `Int32`, `Double` and UUID constructor conversion to
  their type-preserving Extended JSON representations.
- Added canonical `Timestamp({t, i})` and legacy `Timestamp(t, i)` conversion
  with unsigned 32-bit validation and no expression evaluation.
- Added `BinData` conversion with byte-subtype and canonical Base64 validation,
  plus argument-free `MinKey` and `MaxKey` conversion.
- Added deterministic ISO/millisecond `Date` conversion and retained MongoDB
  diagnostics for malformed constructor input inside an object or array.
- Added safe normalization for common MongoDB Shell object syntax with unquoted
  identifier keys and single-quoted strings, while retaining strict full-document validation.
- Added safe MongoDB `/pattern/options` literal conversion to Extended JSON v2
  regular expressions, with escape preservation, sorted options and rejection of `g`.
- Added inert one-argument BSON `Code` conversion and canonicalized signed integer
  wrapper output without evaluating code or accepting scope objects.
- Added safe `BSONRegExp(pattern, flags)` conversion with canonical option ordering
  and rejection of unsupported or repeated flags.
- Added strict `HexData(subtype, hex)` conversion to canonical Extended JSON
  binary values, backed by the shared Base64 encoder.
- Added current `mongosh` `Binary.createFromBase64` and
  `Binary.createFromHexString` display-form conversion with optional subtype handling.
- Added `ObjectId.createFromBase64` and `ObjectId.createFromHexString` conversion,
  with exact 12-byte validation and lowercase canonical `$oid` output.
- Added the current `mongosh` `Long()` alias with strict signed 64-bit validation
  and canonical `$numberLong` output.
- Reused JSON highlighting, folding, search, minify/escape and structured
  conversion actions for successfully converted MongoDB Shell input.

## [0.2.1] - 2026-08-21

### Added

- Added direct in-memory preview for PNG/JPEG Base64 Data URLs whose decoded
  magic bytes confirm the image type; searchable summaries and raw export remain available.
- Added safe PNG/JPEG dimension parsing to binary summaries; images without
  parseable dimensions or above preview limits remain exportable without rendering.
- Added a render-layer smoke test that decodes a PNG Data URL through EUI's
  in-memory image path and rejects malformed or unsupported preview sources.
- Added a current synthetic-data screenshot of the Base64 Data URL image
  preview and dimension summary to both README languages.
- Added conservative one-layer Base64 Data URL detection for text and binary
  payloads, including type-aware export for self-described binary input.
- Added raw `.bin` export for Base64 results that decode to non-displayable
  bytes, while keeping the result viewer searchable and free of binary text.
- Added magic-byte recognition for common Base64-decoded images, documents,
  archives, audio and SQLite databases, with safer matching export extensions.
- Added a reproducible Clang/GCC ASan + UBSan core test preset for local
  stability checks without introducing GitHub CI.
- Added SHA-384 digest and HMAC-SHA384 using the native macOS and Windows
  cryptography providers, with standard-vector coverage.
- Added a manual CRC32 checksum with Hex/Base64 output, standard-vector tests
  and an explicit non-cryptographic warning; CRC32 is not offered for HMAC.
- Added a native PowerShell Windows package validator covering SHA-256,
  packaged files, VersionInfo, CLI behavior, Authenticode status and GUI startup.
- Added a native Authenticode signing helper that validates the certificate,
  signs both GUI and CLI with an RFC 3161 timestamp, and verifies each signature.
- Added strict package validation for valid timestamped Authenticode signatures
  on both Windows executables.
- Added a native PowerShell repository publication check for Windows release
  environments.

### Fixed

- Rejected non-standard Base64 payloads and HMAC keys that mix the standard
  `+/` alphabet with the URL-safe `-_` alphabet, while accepting either form.
- Reduced Windows button/dropdown typography and action-strip spacing so
  format-specific and common actions remain visible at the default window width.
- Fixed digest and HMAC results becoming empty on compilers that evaluate the
  output-vector move before the platform hashing call.
- Made Windows CNG hashing allocate the provider-reported hash object and handle
  empty messages without passing a null input pointer.
- Statically linked the MinGW runtime into Windows GUI and CLI executables so the
  Portable ZIP does not require external GCC, C++ or pthread DLLs.
- Compiled all MSVC sources as UTF-8 so localized strings are independent of the
  active Windows system code page.
- Preserved active Windows IME compositions by ignoring intermediate GLFW
  character callbacks until the selected candidate is committed.

## [0.2.0] - 2026-08-17

### Added

- Added table-driven execution smoke coverage for every registered desktop input
  type and action, including handler applicability, output kind and presentation construction.
- Added a reusable macOS DMG/Windows Portable ZIP validator covering the GUI,
  CLI, runtime assets, metadata, complete license set and forbidden demo files.
- Added an offline `zeus-tools-cli` stdin/file-to-stdout pipeline using the same
  input types, stable action IDs, processing service and 10 MiB boundary as the app.
- Added Unicode Escape/Unescape with explicit `\uXXXX` detection, supplementary
  surrogate-pair support, manual input override and one-layer continuation.
- Added a statically linked processing registry with stable action and input IDs,
  replacing positional UI/dispatch indexes without introducing runtime plugins.
- Registered all explicit core processing modes by functional handler boundary, with
  compile-time completeness checks and a separate ordered auto-detection pipeline.
- Made core processing registrations the single source of stable action IDs, with compile-time
  uniqueness checks and application actions deriving IDs from their processing modes.
- Centralized content labels, compact labels, result syntax, and export extensions in
  complete registered metadata for every content kind.
- Separated detected source kinds from result output kinds so decoded JSON and JWT inspection
  use JSON highlighting and export metadata without losing their source classification.
- Removed redundant structured/tabular result flags; registered output kinds now determine
  syntax highlighting and CSV table presentation without conflicting state combinations.
- Avoided running automatic detection before an explicitly selected input processor, removing
  a redundant full parse for large manually typed inputs.
- Added bilingual README release/download/star/license/platform badges, quick
  links, project support links and direct open-source component acknowledgements.
- Added a versioned automatic-detection regression corpus covering valid,
  invalid, ambiguous and false-positive inputs.
- Added a reproducible detection-quality report with coverage floors and expanded
  the corpus to 55 cases, including common developer-text false-positive boundaries.
- Added `Cmd/Ctrl+F` to focus result search and `Esc` to dismiss the topmost
  open dialog, dropdown or crypto panel.
- Added `Cmd/Ctrl+O` for native file open and `Cmd/Ctrl+S` for result export.
- Added a 10 MiB application-processing benchmark covering detection, formatting,
  presentation-model construction and search for JSON and CSV.
- Added TOML detection, formatting, highlighting, section folding and JSON
  conversion in both directions.
- Added conservative INI/Properties detection, formatting and JSON conversion
  that preserves all values as strings and rejects duplicate keys.
- Added HTML Entity and Hex encode/decode tools plus guarded Unix timestamp
  conversion for exact 10/13 digit candidates.
- Added native file open/export actions and single-file drag-and-drop with a
  10 MB text boundary, UTF-8 BOM handling and no recent-file history.

### Fixed

- Prevented unexpected parser exceptions from terminating the CLI, while keeping
  its fallback diagnostic free of input fragments; added malformed-input coverage across all processors
  and a subprocess regression for formerly fatal TOML table headers.
- Made package validation reject artifacts without their SHA-256 sidecar and
  expanded repository publication checks to cover current docs, screenshots and licenses.
- Cleared and repainted the complete retained UI surface after layered state
  changes, preventing stale vertical blocks after closing selectors or switching formats.
- Kept the compiled Mach-O deployment target aligned with the declared macOS
  12.0 minimum instead of producing a current-SDK-only binary with a misleading plist.
- Hardened in-memory HMAC key cleanup with non-elidable zeroing across key
  replacement, encoded-key temporaries, input composition and undo/redo snapshots;
  the global Clear action no longer discards the key length before wiping it.
- Prevented CSV table results from being mistaken for an uninitialized view and
  launching another full analysis on every composed frame.
- Parsed explicitly selected CSV input/delimiters only once, omitted the unused
  desktop TSV duplicate and replaced stream-based TSV generation with reserved
  linear output construction.
- Removed a full-input temporary allocation from timestamp action availability
  checks by parsing bounded `string_view` data directly.
- Avoided building a redundant full highlighted text document for CSV results;
  the virtualized table is now the only presentation model retained.
- Reduced large-result peak memory by moving processing/CSV models and removing
  the duplicate result string retained beside the read-only document.
- Prevented synchronous clipboard and file operations from propagating allocation,
  dialog or I/O exceptions through the desktop main loop.
- Avoided copying the complete read-only document before clipboard copy or export.
- Paused automatic processing above 10 MiB, replacing the expensive editable input
  surface with a lightweight size notice and an explicit "Process anyway" action.
- Kept 1-10 MiB desktop input responsive with a UTF-8-safe 16 KiB paged editor;
  each page retains native selection, IME and undo while processing uses all bytes.
- Added a dedicated full-input copy action to the paged editor, keeping ordinary
  selection copy explicitly page-local.
- Bounded rich-text measurement and drawing for pathological multi-megabyte lines;
  the underlying document, search model and clipboard/export content remain complete.
- Preserved source content kinds across format conversions, including JSON-to-CSV
  table presentation, instead of overwriting them with the output kind.
- Kept the common Base64 Encode action as encoding even when the source already
  looks like Base64; the type-specific Decode action remains separate.
- Prevented ordinary JSON arrays from being misclassified as escaped JSON.

## [0.1.0] - 2026-08-14

### Added

- Structural folding for JSON containers, XML elements and YAML indentation blocks in the read-only result view.
- Folding controls use clear minus/plus indicators for expanded and collapsed regions.
- Search navigation automatically reveals matches hidden inside collapsed regions.
- Dropdown selections close synchronously without popup transitions, and structural result changes invalidate the full-window background to prevent stale partial colors after changing Auto/type, language or CSV delimiter options.
- Offline detection and processing for JSON, XML, YAML, CSV, JWT, Base64 and
  URL-encoded text.
- JSON/YAML/XML conversions, JSON escape/unescape and JSON-to-CSV preview.
- Read-only syntax-highlighted result view with selection, copying and search.
- Virtualized CSV table with delimiter/header controls and exact match ranges.
- MD5, SHA-1, SHA-256, SHA-512 and HMAC tools.
- Manual one-layer continuation for nested Base64, URL encoding and escaped
  JSON, with a visible processing chain and unchanged source input.
- HMAC message-source selection, UTF-8/Hex/Base64 key decoding, masked key
  entry and active in-memory key cleanup when the panel closes.
- System/light/dark themes and ten interface languages.
- macOS DMG and Windows portable ZIP packaging configuration.
- Localized About dialog with project, license and open-source acknowledgement
  links.

### Changed

- Replaced the formatted output layer with a read-only rich text view that
  supports normal character/word selection, copying and exact search matches.
- Added a bounded draggable splitter so the input and result areas can be
  resized without hiding either workspace.
- Reorganized context-sensitive actions by detected input type and kept common
  encoding actions at the end of the action bar.

### Fixed

- Prevented stale partial colors after type, language, theme and CSV option
  changes by invalidating the complete window when required.
- Hardened background processing and CSV parsing so malformed input reports a
  concise error instead of terminating the application.
- Corrected CSV cell-level search highlighting, popup layering and several
  alignment, font-size and first-render issues.

### Security

- XML DTD/entity rejection, constrained YAML parsing and local-only processing.

[Unreleased]: https://github.com/cubehead/zeus_tools/compare/v1.1.0...HEAD
[1.1.0]: https://github.com/cubehead/zeus_tools/releases/tag/v1.1.0
[1.0.0]: https://github.com/cubehead/zeus_tools/releases/tag/v1.0.0
[0.2.1]: https://github.com/cubehead/zeus_tools/releases/tag/v0.2.1
[0.2.0]: https://github.com/cubehead/zeus_tools/releases/tag/v0.2.0
[0.1.0]: https://github.com/cubehead/zeus_tools/releases/tag/v0.1.0
