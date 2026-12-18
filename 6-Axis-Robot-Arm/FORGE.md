# FORGE.md

<!-- What Forge remembers about this project, loaded into every chat here. Edit it freely: keep one fact per bullet, under these headings. -->

## Goal

## Requirements and constraints

## Parts

## Decisions

## Rules

## Gotchas
- In run_fea thermal/static on double-ended trunnion housings like ElbowHarmonicHousing, fix only one axial face (locating/floating) rather than both opposing trunnions, and fillet sharp 90 deg fork/trunnion steps before running high-load or fine-mesh static FEA.
- J1BearingCollar requires mesh_mm: 2.5 (or finer) in run_fea because its 1 mm chamfer and thin M4 bolt walls fail the default 4.42 mm mesher.

## Plan
