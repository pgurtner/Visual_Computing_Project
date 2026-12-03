# task

this is all covered by the basic geometry pose estimation. The face detection idea might break with the "known" physical
target requirement, but this is an add-on and I think it still counts.

* capture a live camera stream using OpenCV
* use appropriate camera calibration parameters
* detect and track a known physical target
* estimate the target/camera pose using the techniques developed in Assignment 2
* transfer the estimated pose into the OpenGL rendering pipeline
* render virtual 3D content using your own OpenGL renderer
* display the camera image as the background of the OpenGL application
* correctly align the virtual content with the tracked physical target
* update the virtual content continuously as the camera or target moves

## submission requirements

Your submission must include:

- the required project report
- a demonstration video
- source code + Readme File
- AI declaration as an appendix. Please also declare your "non-use" if you have not used AI, to make this as explicit as
  possible.

## pipeline

Camera Image

→ Target Detection / Tracking

→ Pose Estimation

→ Coordinate-System Conversion

→ OpenGL View / Projection

→ 3D Rendering

→ Augmented Reality View

A central part of the project is correctly handling the coordinate systems and conventions used by OpenCV and OpenGL.

# plan

we don't have to display the reference image right? Then we can avoid the tedious image concatenation.

## code structure

* while not closed:
    * draw webcam:
        * capture live webcam
        * render webcam
    * draw geometry:
        * detect and track target
        * estimate pose
        * coordinate system conversion
        * coordinate projection
        * render geometry

## todo

0. Pokémon implementieren: https://learnopengl.com/Model-Loading/Assimp
    6. check all the why does learnopengl.com do this?
1. Standard-Experimente für basic geometry und Pokémon überlegen
    1. das jitter und instabile Achse untersuchen: parameter von ransac aufruf, verschiedene pair picking algorithmen,
       gescheit untersuchen welche Situationen besonders problematisch sind, auch bissi anderes Zeug schon mal, Fehlermetrik: wie oft pro Minute schlägt die pose estimation fehl
2. Code für Experimente schreiben
4. versuchen Probleme wie jitter zu verbessern
5. Report anfangen und Plan machen: wirklich klar abklären, ob das reiner Code report sein soll und ich z. B. an keiner
   Stelle OpenGL-Zeugs oder z. B. SIFT on their own erklären soll
6. use release compile mode for performance tests

5. test distortion handling

note: A3 checkerboard tile side lengths are 3.5 cm

### problems

#### basic geometry pose estimation

* check if grayscale physical ref image is a problem, I thought sift forces everything to be grayscale either way
* too much jittering ->
    * was reduced by using `cv::SOLVEPNP_IPPE`, understand why
    * was reduced by improved intrinsic camera parameters, maybe measure this as an experiment
    * the rudimentary 1:1 mapping should be replaced by something better that doesn't depend on iteration order, that
      might cause flickering or the random mirroring
* sometimes the cube is printed on the back of the phone, same happens with Charmander, it gets mirrored in the
  x-y-plane
* something about the reference scale mentioned by claude:

> Reference scale: physicalWidth/physicalHeight are hardcoded to 0.065 while the scale divides by the reference image's
> own aspect ratio. If the reference isn't square, the metric scaling stretches it, so use the true physical size.

## schnickschnack

* versuchen Handy als Kamera zu nehmen, weil Webcam schon sehr eingeschränkt ist. V. a. bzgl. der
  Distanz: https://www.geeksforgeeks.org/python/connect-your-android-phone-camera-to-opencv-python/,

* Pokémon
* z. B. auf Pokémon-Karten Pokémon abbilden, das hätte auch bisschen was über simples arbeiten nach Vorschrift hinaus
* als simplere Version auch das von Pokédex 3d pro glaube ich mit den checkerboard-like Bildercodes
* in einem scanning-Modus (Hintergrund muss ruhig sein) die features von einem sich bewegenden Gesicht abspeichern und
  dann face tracking machen
* die face detection könnte man zu object detection abstrahieren, aber das bricht tatsächlich mit der Aufgabenstellung,
  weil man dafür kein feature matching mehr unbedingt braucht, sondern eher rein mit den Featurepunkten aus dem
  Kamerastream arbeiten würde
* -> Pokémon it is, auch wenn das vermutlich alle machen

### Pokémon

* mehrere Karten in den Dateien haben, die laden und features detecten, sollte schnell gehen, nachdem wir in jedem
  einzelnen Frame schon features bestimmen
* dann webcam features mit den Pokémon-Karten matchen und bestes match nehmen, daraus kriegt man auch gleich die
  Homographie für die pose estimation
* dann 3d Pokémon-Modell abbilden
* todo: wo kriegt man die möglichst legal her? Wikis haben die denke ich nicht rumliegen
* models von https://models.spriters-resource.com/3ds/pokemonxy/asset/291943/

# experiments

Experimental Design

You should conduct at least two meaningful experiments or systematic tests of your system.

For each experiment, clearly describe:
Research Question

What aspect of your system are you investigating?

For example:

    How does camera-to-target distance affect pose-estimation accuracy?

Independent Variable

What will you systematically change?

Examples include:

    distance;

    viewing angle;

    image resolution;

    lighting;

    level of occlusion.

Dependent Measure

What will you measure?

Examples include:

    positional or rotational error;

    reprojection error;

    tracking success rate;

    pose jitter;

    number of inlier correspondences;

    processing time;

    frames per second.

Experimental Procedure

Clearly describe how the measurements were collected.

Where appropriate, use:

    several experimental conditions;

    repeated measurements;

    controlled camera or target configurations;

    multiple trials.

Avoid drawing conclusions from a single observation.
Results

Present the results in a suitable form, for example:

    plots;

    tables;

    error measurements;

    screenshots;

    visual comparisons.

Interpretation

Explain what the results tell you about your system.

Also discuss possible sources of error and limitations of the evaluation.

# notes for report

Packages: those from assignment 1+2 and: assimp (https://github.com/assimp/assimp/blob/master/Build.md)

AI usage: bug finding, chatting about approaches, some trivial things like cube geometry in constants.h