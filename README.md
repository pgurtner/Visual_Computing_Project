# todo

SIFT: mehr jitter, aber tilting ist korrekt. offset-tilt ist auch vorhanden.
ORB: schneller, deutlich weniger jitter, tilting funktioniert nicht richtig. Offset-tilt ist auch vorhanden.
-> mach daraus ein experiment und dann zählt das auch gleich mit in den report rein :)

note: A3 checkerboard tile side lengths are 3.5 cm

## final roadmap

1. verschiedene PnP-Varianten probieren und in richtigem Experiment testen (bedenke, dass robustes matching irgendwie
   drankommen muss!, z. B. IPPE hat das gar nicht per default)
2. wenn dadurch noch nicht gefixt, schauen ob das tilt-offset innerhalb von fixem Zeitfenster (z. B. 30min) behoben
   werden kann, nicht zu viel Zeit reinstecken
3. Code finalisieren
4. Unused code rauswerfen (ja, auch GeometryPrinter)
5. Weitere Experimente, die nicht groß irgendwie Maßbänder usw. brauchen, z. B. inlier count vs. keypoint count, evtl.
   noch weitere match picking algorithmen, bei performance tests release-profile beim Kompilieren benutzen
6. Report schreiben
7. demo video machen
8. PLATFORM COMPATIBILITY
9. AI declaration
10. Code grob mit doc comments versehen

# notes for report

Packages: those from assignment 1+2 and: assimp (https://github.com/assimp/assimp/blob/master/Build.md)

AI usage: help in bug finding, chatting about approaches, some trivial things like cube geometry in constants.h, C++ specific
help like how to manage copy/move semantics, quick check of plausibility of the direction of an approach to avoid having to read through masses of documentation or algorithm descriptions without it actually being applicable