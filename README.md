# HSA cTab

Source of the cTab-based addons that ship inside **House Solus Armory (HSA)**, the House Solus Arma 3 mod on the Steam Workshop.

These folders are a fork of [jetelain's cTab](https://github.com/jetelain/cTab), itself a fork of [Riouken's cTab](https://github.com/Riouken/cTab). Like upstream, they are licensed under the **GNU General Public License v2.0** (see `LICENSE` and the `LICENSE` and `AUTHORS.md` in each folder).

| Folder | What it is |
|---|---|
| `addons/ctab`, `ctab_core`, `ctab_main`, `ctab_compass`, `ctab_intel`, `ctab_messaging`, `ctab_rangefinder` | The forked tablet, in the House Solus look, with HSA's hooks for its map overlays and helmet cams |
| `addons/ctab_bridge` | Messaging bridge between the Solus devices and other mods' tablets, through their public CBA events |

Only these folders are GPL. The rest of HSA is not part of this repository and stays under its own license.

The addons build with [HEMTT](https://github.com/BrettMayson/HEMTT) under the `z\HSA\addons\` prefix (see each folder's `$PBOPREFIX$`).
