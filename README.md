# geant4-cherenkov-beam-diagnostic
Geant4 optical modelling of an aerogel Cherenkov beam diagnostic for ultrafast electron beam measurements.
# Geant4 Cherenkov Beam Diagnostic

Independent Geant4 simulation study of an aerogel Cherenkov beam diagnostic for relativistic electron beams, with emphasis on photon yield, chromatic dispersion, Rayleigh scattering, optical absorption, Cherenkov angle reconstruction, and photon time-of-arrival analysis relevant to streak-camera-based bunch-length diagnostics.

This work was developed as an independent beam diagnostics and accelerator instrumentation project. The optical model is benchmarked against a published Cherenkov diagnostic study for an accelerator beamline, but the present implementation is an independent Geant4 reconstruction and analysis rather than part of that facility project.

---

## Project Overview

Cherenkov-based optical diagnostics are attractive for ultrafast electron beam measurements because they provide prompt optical signals that can be coupled to streak cameras and other time-resolved detectors. In this project, an aerogel radiator is modelled in Geant4 to study the generation and transport of Cherenkov photons under progressively more realistic optical assumptions.

The work compares simplified and wavelength-dependent optical models and examines how detector spectral sensitivity and material optical properties influence:
- total detected photon yield,
- Cherenkov ring geometry,
- reconstructed Cherenkov angle,
- photon time-of-arrival distribution,
- chromatic broadening and scattering effects.

---

## Objectives

The main objectives of this project are to:

- simulate Cherenkov photon production from relativistic electrons in an aerogel radiator using Geant4,
- study the effect of detector spectral sensitivity on the detected photon yield,
- implement wavelength-dependent refractive index, Rayleigh scattering, and optical absorption,
- reconstruct the Cherenkov angle from detector-plane hit distributions,
- analyze photon arrival-time versus energy behaviour for streak-camera-based bunch diagnostics,
- benchmark the simulation against a published Cherenkov diagnostic study.

---

## Simulation Configuration

### Electron Beam
- Particle: electron
- Beam energy: 50 MeV
- Beam size: σx = 1 mm, σy = 1 mm
- Angular divergence: σθ = 1 mrad
- Energy spread: 0.1%
- Temporal spread: 1 ps
- Primary particles: 100 electrons per event

### Radiator
- Material: aerogel
- Thickness: 5 mm
- Density: 0.20 g/cm³
- Transverse dimensions: 50 × 50 mm²

### Detector / Geometry
- Detector type: silicon detector plane
- Detector size: 70 mm × 70 mm
- Drift distance from radiator exit: 50 mm

### Physics in Geant4
- `G4EmStandardPhysics`
- `G4OpticalPhysics`
- Cherenkov photon generation
- Rayleigh scattering
- optical absorption

---

## Optical Models Investigated

### Model A — Idealized Cherenkov Generation
- Constant refractive index
- Broad optical generation range
- No scattering
- No absorption

This model is used as a baseline to visualize Cherenkov cone formation and estimate photon yield under simplified assumptions.

### Model B — Spectral Acceptance Limited Model
- Constant refractive index
- Photon detection restricted to the detector sensitivity window
- No scattering
- No absorption

This model isolates the effect of detector spectral acceptance on photon yield.

### Model C — Full Wavelength-Dependent Optical Model
- Wavelength-dependent refractive index
- Rayleigh scattering
- optical absorption
- detector-plane hit analysis
- photon time-of-arrival analysis

This is the most realistic model in the project and is used for ring reconstruction, photon timing analysis, and optical transport studies.

---

## Main Results

The simulation shows that optical modelling assumptions strongly affect the predicted detector response.

### Key findings include:
- restricting the optical spectrum to the detector-sensitive range produces a large reduction in detected photon yield,
- wavelength-dependent optical properties introduce a further reduction in yield,
- the reconstructed Cherenkov angle is approximately **18.7°** for the full optical model,
- the detector-plane hit distribution forms a measurable Cherenkov ring whose radius is consistent with the reconstructed angle,
- the photon time-of-arrival distribution remains dominated by a prompt component but develops a small delayed tail due to optical transport effects,
- chromatic dispersion causes energy-dependent broadening of the ring and timing distributions.

---

## Current Scope and Limitations

The current implementation models the **radiator → photon transport → detector** segment of the diagnostic chain. It does **not yet** include a complete downstream optical beamline with mirrors, collimation optics, or the full geometry of any specific accelerator diagnostic system.

For this reason, comparisons with published Cherenkov diagnostic studies should be interpreted as **first-order benchmarking** rather than one-to-one reproduction of a complete experimental beamline.

---

## Repository Structure

```text
geant4-cherenkov-beam-diagnostic/
├── src/          # Geant4 source files (.cc)
├── include/      # Geant4 header files (.hh)
├── macros/       # Geant4 macro files
├── data/         # optical property tables / input files
├── results/      # figures, plots, screenshots
├── docs/         # report / notes / PDF documentation
├── CMakeLists.txt
├── README.md
└── .gitignore