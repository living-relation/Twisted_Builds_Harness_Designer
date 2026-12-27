# What is built (feature map)

What each finished feature does and where its code lives. Add to it in the same pull request as the feature.
The current goal and next step are in `STATE.md`; open work is in `BACKLOG.md`. Moved word for word out of
`AGENTS.md` on 2026-12-27 (D-2026-12-27-feature-map), except the two lines on the v0.1.1 release.

- M1-M5 done and on `main`. M6 polish done (autosave/recovery, help, accessibility,
  translations scaffolding). Hands-on testing fixes on `main`: splices inside the loom
  (type a splice stub's length to place it that far from the connector, or drag it onto the
  loom), several splices side by side at one loom point (`LayoutNode::sharedRefIds`),
  Show Bundle Diameters on by default. Split view (View > Split Schematic and Layout, Ctrl+\,
  side by side or stacked; off by default), Place All for unplaced items, a splice partway
  along a run labeled with the run's total length on two lines ("N inches total" /
  "branch length", `calc::spliceRunLengthMm`), and splice stubs placed by distance that walk
  through forks along the path most of their wires take, all merged to `main`. Splices go anywhere in the loom: a typed distance can end on a bend/fork (the splice takes its place), and a splice dragged, or its lead drawn, onto any segment, branch point or other splice goes there (`LayoutView::placeSpliceOnPoint`/`placeSpliceInSegment`, `stubOfSplice`); a lead drawn onto a segment's middle branches off inside it. Views fit themselves to the drawing when a harness opens, when first shown, and on a sheet switch (`CanvasView::fitWhenShown`; resizes refit until the user zooms, pans or clicks). **M6 packaging merged to `main`** (Release workflow run by hand
  builds all four files; macOS bundle is `twisted-harness-designer.app` because Qt 6.8's
  deploy step breaks on spaces, renamed in the dmg): `ci.yml` (PRs/manual only; never add workflows that run on every push) and
  `release.yml` (on `v*` tag: AppImage built in AlmaLinux 8 for glibc 2.28, Inno Setup
  installer with per-user/all-users choice + `.tbh` association + portable zip, universal
  macOS 12+ dmg, ad-hoc signed; draft GitHub Release). Details in `packaging/README.md`.
  Unsigned by the user's choice. v0.1.0 and v0.1.1 were released by the original project (`README.md`);
  this fork has no tags or releases of its own (checked 2026-12-27).
- M7 printable build package merged to `main`: File > Export Build Package (PDF) writes layout,
  schematic, cut list (sorted for cutting) and pinout sheets with a title block
  (`src/app/print/PdfExport.*`, rows from `src/core/bom/BuildSheets.*`); harness `partNumber`.
- Schematic sheets (KiCad-style pages) merged to `main`: sheet tabs
  above the schematic (`schematic/SheetTabBar.*`), `Schematic::sheets` plus a `sheetId` on
  placements and schematic notes (empty = first sheet; no schema bump), off-sheet wire tags
  (`WireItem::setOffSheet`), sheet edits in `EditOps` (`addSheet`/`removeSheet`/`moveSheet`/
  `moveToSheet`), PDF prints all sheets side by side then one page per sheet. Items can be
  shared across sheets (`SchematicPlacement::alsoOn`, paste onto another sheet reuses items by
  id + label, Place > Add Existing Item to Sheet); wires remember their sheet
  (`Schematic::wireSheetKey`, rules in `wireSheets()`). Tested by the user.
- Flying leads, eyelets, ring terminals and bare ends are `FreeEnd` entities (schema 2,
  `freeEnds.json`; v1 files migrate on open), placed on the schematic like splices
  (Place > Add Flying Lead F / Add Eyelet E) and wired from their leads. Merged to `main`.
- Canvas pan preferences (branch `canvas-pan-preferences`, merged to `main` with the v0.1.1
  features): Edit > Preferences picks
  an extra pan input (right drag, where a right-click without movement still opens the menu, or
  Space + left drag; middle drag always pans) and "Scroll wheel pans" (Ctrl+wheel zooms); pinch
  zooms; touchscreens: one finger = left button, two fingers pinch zoom + pan
  (`CanvasView::handleTouch`). Panning is intercepted in `CanvasView::viewportEvent` before subclasses see the mouse.
- **v0.1.1 feature set merged to `main`** (2026-11-18; built on branch `v0.1.1-features`, on `canvas-pan-preferences`;
  touch pinch/pan, pin table bulk edit + Plug P/N column, circuit IDs, Wired to column /
  Connect Pin To, connector/terminal/seal/plug library with seed data, CSV import and fit
  warnings, layout labels with covers, zip ties, backshells/strain relief, cutting a wire
  (Cut Wire Here / Replace Cut with Splice) and factory wires/connectors left out of the
  BOM for add-on harnesses; wires remember the splice/free end lead they use, `Wire::leadA/leadB`;
  schema 3). Since the draft: both cut ends of a cut share one layout point
  (`LayoutNode::sharedRefIds`, was `sharedSpliceIds`), Cut Wire Here asks the cut's distance
  along the route, cut points are labeled with the distance from the nearest factory connector,
  factory-only layout parts are faded (View > Show Factory Harness hides them) and the PDF
  prints the layout with and without them (plan section 5c). Tester requests (plan section
  5d): schematic outlines (notes with `frameSize`, Place > Add Outline, O; dragging the edge
  moves what is inside), ground/chassis/power `symbol` on splices and free ends (Add Ground,
  G), autosave status in the status bar, wire end handles, renamed circuit text follows its
  net (`renameCircuitText`), optional circuit text suggestions (off by default). Cuts placed like splices (plan section
  5e): the two cut ends know each other (`FreeEnd::pairedCutId`) and go to one layout point,
  which drags/types into a loom like a splice (`isLoomPoint`). Bug review fixes (plan 5f: factory sleeving left out of the
  BOM unless `addOnSleeving`, unplug clears the plug P/N, labels/ties follow a moved splice) and
  `main`'s example harness are included. Details and decisions: `docs/V0.1.1_PLAN.md`. Twisted / shielded cables (plan 5g): `Cable` entity in `cables.json` (**schema 4**), any number of conductor wires
  plus an optional shield wire, built or bought, twist take-up setting, Cables BOM tab,
  `CablePanel`; the conductors are drawn twisting around each other on the schematic
  as one loose twisted bundle along the whole route past straight leads, kept off other wires'
  lines (`CableItem`, `WireItem::setLeadsOnly`, plan 5g item f) and along layout bundles (`WireStripe::twist`),
  helix math in `ui/Twist.*`. Last feature for v0.1.1.
- Shared parts show every wire (fork PR 1, merged to `main` 2026-12-18): on a part shared
  across schematic sheets, wires drawn on another sheet show as short leads ending in the off-sheet
  mark (grey dot, blue ring, blue arc above; it replaced the arrow flag), labeled with the far end and
  its sheet; View > Show Other Sheets' Wires turns them off (`SchematicScene::setShowOtherSheetWires`,
  QSettings `view/otherSheetWires`, PDF option too). Shared items carry a "Shared with: <sheets>"
  caption (`PlacedItem::setSharedWith`). Layout underlay picture (same branch): Place > Layout
  Underlay... (`UnderlayDialog`, `SetUnderlayCommand`), `Harness::underlay`, drawn by
  `LayoutScene::updateUnderlay` as a faded pixmap under everything; stored as `layout.json`
  "underlay" + entry `layout-underlay.png|.jpg` (no schema bump).
- Shields drawn with their cable (fork PR 2; user review 2026-12-22): a shield wired at one end and trimmed back at the other is the cable's dashed
  outline along the jacket, leaves the jacket at its wired end like a wire, ends with the jacket
  ("shield floats"), and its bare end is not drawn (`SchematicScene::applyShieldEnds`,
  `CableItem::shieldExit/setShieldTip`); details in `docs/V0.1.1_PLAN.md` 5g.
