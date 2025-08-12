Problem 1: 2D CAD Geometry Editor

Objective: Build a 2D geometry editor that allows users to create, manipulate, and visualize simple shapes (lines, circles) 
in a CAD-like environment, demonstrating computational geometry and 2D graphics skills relevant to CAD systems.

Description:
You are tasked with creating a C++ application that lets users define 2D shapes (lines and circles) via a text-based 
interface and renders them using SFML (Simple and Fast Multimedia Library). The application should:

* Parse user input to create shapes (e.g., a line defined by two points, a circle by center and radius). 
* Compute intersections between shapes (e.g., line-circle, circle-circle). 
* Render the shapes in a window with basic zoom/pan functionality. 
* Export the scene to a text file for reloading.

This mimics tools used in CAD systems for 2D drafting and visualization, requiring computational geometry and graphics 
programming.

Deliverables:
1. A C++ application using SFML for rendering. 
2. Classes for geometric primitives (Line, Circle) with methods for intersection calculations. 
3. A text-based command parser (e.g., “add line (0,0) (1,1)”, “add circle (2,2) 1.0”). 
4. Rendering window with zoom (mouse wheel) and pan (click-drag) controls. 
5. File I/O to save/load scenes (e.g., as JSON or custom format). 
6. A README with build instructions, usage guide, and design decisions.

Requirements:
* Use C++17 or later. 
* Implement intersection algorithms (e.g., line-circle intersection using quadratic equations). 
* Ensure robust error handling (e.g., invalid input, degenerate cases like zero-radius circles). 
* Keep the code modular and well-documented. 
* Bonus: Add a feature to snap shapes to a grid for CAD-like precision.

Evaluation Criteria:
* Correctness (30%): Accurate geometry calculations and rendering. 
* Code Quality (30%): Clean, modular C++ with proper memory management and error handling. 
* Functionality (20%): Support for all required features (parsing, rendering, zoom/pan, file I/O). 
* Usability (10%): Intuitive interface and clear documentation. 
* Performance (10%): Efficient rendering and intersection calculations.