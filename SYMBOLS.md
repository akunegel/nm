# `ft_nm` Symbol Types

This table lists the symbol type characters produced by `ft_nm` (matching GNU `nm` defaults) and the ELF conditions that produce them.

| Symbol | Meaning | Defined / Undefined | ELF condition in `ft_nm` |
|--------|---------|---------------------|--------------------------|
| `U` | Undefined symbol | Undefined | `st_shndx == SHN_UNDEF`, non-weak binding |
| `w` | Undefined weak symbol (non-object) | Undefined | `st_shndx == SHN_UNDEF`, `STB_WEAK`, not `STT_OBJECT`/`STT_COMMON` |
| `v` | Undefined weak object | Undefined | `st_shndx == SHN_UNDEF`, `STB_WEAK`, `STT_OBJECT` or `STT_COMMON` |
| `C` | Common symbol | Defined (common) | `st_shndx == SHN_COMMON`; printed value is `st_size` |
| `A` / `a` | Absolute global / local symbol | Defined | `st_shndx == SHN_ABS`; `A` for global, `a` for local |
| `T` / `t` | Text / code symbol | Defined | Section has `SHF_EXECINSTR`; `T` global, `t` local |
| `D` / `d` | Initialized writable data symbol | Defined | Non-`SHT_NOBITS`, `SHF_ALLOC`, `SHF_WRITE`; `D` global, `d` local |
| `R` / `r` | Read-only allocated data symbol | Defined | Non-`SHT_NOBITS`, `SHF_ALLOC`, no `SHF_WRITE`; `R` global, `r` local |
| `B` / `b` | BSS / uninitialized data symbol | Defined | `SHT_NOBITS` (allocated or not); `B` global, `b` local |
| `N` / `n` | Non-allocated read-only file-backed symbol | Defined | Non-`SHT_NOBITS`, no `SHF_ALLOC`, no `SHF_WRITE`; `N` global, `n` local |
| `W` | Defined weak symbol (non-object) | Defined | `STB_WEAK` (defined), not `STT_OBJECT`/`STT_COMMON` |
| `V` | Defined weak object | Defined | `STB_WEAK` (defined), `STT_OBJECT` or `STT_COMMON` |
| `i` | GNU indirect function (IFUNC) | Defined | `STT_GNU_IFUNC` (defined, upper or lower case `i`) |
| `u` | GNU unique global symbol | Defined | `STB_GNU_UNIQUE` |
| `?` | Unknown / unclassified symbol | — | Unsupported binding/section combination or invalid section index |

## Notes

- Uppercase symbols are global; lowercase symbols are local, except `u`, `v`, `w`, and `i`, which are lowercase by GNU `nm` convention.
- `STT_FILE` and `STT_SECTION` symbols are skipped, matching GNU `nm` default behavior.
- Symbols classified as `U`, `w`, or `v` are printed without an address; all other symbols print their value (`st_value`, or `st_size` for `SHN_COMMON`).
