# What Changed Vs Upstream

This page exists so readers can quickly see the contribution boundary.

## 1. What Is Primarily Upstream

These parts largely come from upstream or vendor ecosystems:

- the SONIC / GR00T body teleoperation stack
- the PICO manager ecosystem and its body teleop pipeline
- the robot-side BrainCo / Unitree hand-service path
- the robot-side low-level DDS conventions

This repo does not claim authorship of those full stacks.

## 2. What This Repo Adds

This repo's contribution is the integration layer:

- compatible hand-control mapping that coexists with body teleop
- deployment packaging for two modes
- wireless/onboard-heavy hand bridge layout
- practical network, NIC, port, and DDS documentation
- startup, troubleshooting, and system-boundary explanations

## 3. Practical Delta Table

| Area | Upstream / external base | This repo's delta |
|---|---|---|
| body teleop | SONIC / GR00T body stack | keep it intact and integrate around it |
| PICO body input | existing manager ecosystem | align body and hand coexistence rules |
| Revo hand service | vendor / robot-side service path | treat as dependency and document how to drive it safely |
| hand bridge | partial local integration code | package it as wired and wireless variants |
| docs | fragmented internal notes in many places | unify into a public, reproducible explanation |

## 4. Why This Page Matters

Readers often want to know:

- whether they are downloading a new body stack,
- whether the repo is official,
- whether the hand service is fully included,
- whether the claimed contribution matches reality.

This page answers those questions directly.
