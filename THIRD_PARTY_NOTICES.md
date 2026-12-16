# Third-party notices

Zeus Tools depends on the following open-source projects. The dependency source
and its complete license text remain authoritative.

| Component | Version/reference | License |
| --- | --- | --- |
| [EUI-NEO](https://github.com/sudoevolve/EUI-NEO) | pinned commit `6daac649d875806b28d636699d221f7f5717a08b` | Apache License 2.0 |
| [pugixml](https://github.com/zeux/pugixml) | v1.16, commit `c8033ce9d039e7f9d134877c363397b3cfe20816` | MIT License |
| [PCRE2](https://github.com/PCRE2Project/pcre2) | 10.50, commit `0553d50c83f3862d5100518110f83ff7f7fe3e49` | BSD-3-Clause WITH PCRE2-exception |
| [yaml-cpp](https://github.com/jbeder/yaml-cpp) | yaml-cpp-0.9.0, commit `56e3bb550c91fd7005566f19c079cb7a503223cf` | MIT License |
| [toml++](https://github.com/marzer/tomlplusplus) | v3.5.1, commit `efd80e03356af65c7d4e61c56ffb326b34f8d0f4` | MIT License |
| [Font Awesome Free](https://fontawesome.com/) | 7.2.0 desktop font, supplied by EUI-NEO | Font: SIL OFL 1.1 |
| [Primer Octicons](https://github.com/primer/octicons) | `mark-github-24` | MIT License; GitHub mark subject to GitHub logo guidelines |

EUI-NEO in turn includes or links open-source libraries such as FreeType, GLFW,
libpng, md4c, yyjson and zlib. Their license texts are present in the EUI-NEO
source tree fetched for a build. Binary release preparation must review the
exact packaged dependency set and include any notices required by those
licenses.

The current EUI-NEO build statically uses FreeType (FreeType License or GPLv2),
GLFW (zlib/libpng license), libpng (PNG Reference Library License 2.0), md4c
(MIT), yyjson (MIT), zlib (zlib license) and tray (MIT), depending on platform.
Complete license texts for the locked direct dependencies and bundled runtime
components are stored in [`docs/licenses/`](docs/licenses/) and included in
binary packages under `licenses/`.

Zeus Tools application artwork under `resources/icons/` is distributed under
the project's MIT License.
