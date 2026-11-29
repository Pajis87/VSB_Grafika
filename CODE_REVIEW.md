# Code review of `Src/`

Every file under `Src/` (and, for cross-checking, the shaders in `Assets/shaders/`) was read.
Line numbers refer to the working copy as of 2026-11-29 **including the uncommitted changes** in
`Firefly.cpp`, `ObjectManager.cpp` and `SceneManager.cpp`.

Every problem has a unique number **#N**, so you can ask e.g. *"fix #7"* or *"fix #3, #12 and #40"*.

Severity tags:

- 🔴 **BUG** – wrong behaviour, crash or undefined behaviour that can actually happen
- 🟠 **RISK** – works today, but breaks easily or under specific conditions
- 🟡 **DESIGN** – bad architecture / coupling / maintainability
- 🔵 **PERF** – needlessly slow
- ⚪ **CLEANUP** – naming, dead code, style, consistency

---

## Table of contents

1. [Big picture – how the app is built and what is wrong with it](#1-big-picture)
2. [Bugs](#2-bugs) (#1 – #22)
3. [Architecture / design problems](#3-architecture--design-problems) (#23 – #48)
4. [Performance](#4-performance) (#49 – #60)
5. [Error handling & robustness](#5-error-handling--robustness) (#61 – #70)
6. [Code quality, naming, consistency](#6-code-quality-naming-consistency) (#71 – #92)
7. [Comments that do not match the code](#7-comments-that-do-not-match-the-code) (#93 – #100)
8. [All TODO comments and how to implement them](#8-todo-comments) (#101 – #117)
9. [Unused files, classes, methods, variables](#9-unused-code) (#118 – #127)
10. [Build system](#10-build-system) (#128 – #132)
11. [Suggested fix order](#11-suggested-fix-order)

---

## 1. Big picture

### How it is built now

```
main()
 └─ Application (singleton, also a Subject for window-resize)
     ├─ ModelManager          map<string, unique_ptr<Model>>          (vertex data compiled in from Assets/models/*.h)
     ├─ ShaderProgramManager  map<string, unique_ptr<ShaderProgram>>
     ├─ TextureManager        map<string, unique_ptr<Texture>>
     ├─ MaterialManager       map<string, unique_ptr<Material>>        (shader + texture + a few uniforms)
     ├─ ObjectManager         map<string, unique_ptr<DrawableObject/Camera/Light>>
     │                        setupObjects(): one 530-line function creating objects of ALL scenes
     └─ SceneManager          map<string, unique_ptr<Scene>>
                              setupScenes(): looks the objects up again BY NAME and puts them into scenes

Scene: raw pointers to DrawableObjects + Lights + active Camera, one shared lights UBO
DrawableObject: Model* + Material* + TransformComponent* (raw, nobody owns it)
Transforms: Composite pattern (TransformComposite / Translate / Rotate / Scale / NoTransform)
Observer pattern: Transform → Camera → ShaderProgram (view/proj uniforms),
                  Transform → Light → Scene (lights UBO),
                  Transform → InstancedDrawableObject, Transform → SplineCurve
Input: GLFW callbacks → Application, which contains all game logic for picking/placing/dragging.
```

### What is wrong with it, in short

1. **Ownership of transforms is undefined.** Every `new Translate/Rotate/Scale/TransformComposite`
   (thousands of them: 2000 trees × 5 allocations, etc.) is leaked. They are shared between objects
   (car ↔ lights ↔ wheels, camera ↔ flashlight, control point ↔ spline), so nobody can delete them safely.
   Use `std::shared_ptr`, or give each `SceneObject` its own transform that owns its children and only
   points to a *parent* (a classic scene graph: `parent` pointer + local TRS + cached world matrix).
2. **Changes do not propagate up the transform tree.** When a child inside a `TransformComposite`
   changes (e.g. `Earth::orbit_rotation_transform->modifyRotate`), the composite does **not** notify its
   observers. That is why lights must attach to `getComposite(0)` of their own transform, and why
   the flashlight/firefly/reflector lights need hand-written `attach` calls in two different managers.
   A composite should observe its children and forward the notification (and cache its matrix with a dirty
   flag, see #49).
3. **The camera is wired into shader programs.** `ShaderProgram` observes *one* `Camera`, and `Scene`
   calls `setCamera` on every object's shader. Material swaps (selection) then need a manual
   `setCamera` call. The standard solution is a *camera UBO* (view, projection, camera position)
   bound to binding point 1, uploaded once per frame (exactly like the lights UBO). Then shaders do not
   need to know about cameras at all, and `Scene::setActiveCamera`, `DrawableObject::setCamera` and
   `ShaderProgram::setCamera/updateObserver` disappear.
4. **Scene content is defined in two places and connected by string names.** `ObjectManager::setupObjects`
   creates `"firefly0".."firefly19"`, `SceneManager::setupScenes` re-fetches them with a hard-coded `20`.
   The same goes for 8 reflectors, 4 lights, 4 wheels and 25 control points. Any change has to be made in
   both places. Better: one builder per scene (`buildForestScene(Scene&, Managers&)`) that creates
   objects and adds them to the scene immediately. String lookup can stay only where it is really
   needed (UI/picking).
5. **`Application` is a god class.** It does window creation, the main loop, camera controller (WASD + mouse look),
   object picking, object placing, control point dragging, flashlight toggling and scene switching, partly in
   global variables. Split it into `Window`, `InputState`, `CameraController`, `EditorTool`/`ObjectPlacer`
   and `Renderer`.
6. **Everybody calls the singleton.** `Camera`, `Car`, `Firefly`, `Reflector`, `Triangle`, `Wheel`,
   `MovingSuperman` call `Application::getInstance()` to get the delta time or the aspect ratio. Pass
   `deltaTime` to `update(float dt)` and store the aspect ratio in the camera.
7. **Rendering is immediate and state-heavy.** Each `setVariable` switches the program, looks up the uniform
   location by string and switches back, and there are ~7 of them per draw call (#50).
8. **Inconsistent error strategy.** `exit()`, `exit(-1)`, `exit(1)`, `return -1` (ignored by the caller),
   `printf` + `exit`, and exceptions are all mixed (#61).
9. **"Fat" transform interface.** `TransformComponent` declares `modifyTranslate/Rotate/Scale` both with and
   without an index, and they throw by default. Callers use magic indices (`modifyRotate(2, …)`) that
   depend on the order in which the composite was built (#29).
10. **Vertex layouts are implicit.** A model is just floats plus `{3,3,3}`. Nothing records whether the
   attributes are pos/color/normal or pos/normal/color, and the two orders really are mixed (#41). A mismatch
   with a shader only shows as wrong colors at runtime.

---

## 2. Bugs

### #1 🔴 Clicking before any scene is selected crashes the app (null dereference)
**Where:** `Src/Application.cpp:14`, `:344-350`
**Why:** `mode` starts as `"PLACE"`, a value no key sets and no branch handles specifically, so a left click
falls into the `else` branch. That branch calls `sceneManager.getActiveScene()->getActiveCamera()`, and
`activeScene` is `nullptr` until a number key is pressed. Clicking right after start segfaults. The same
`getActiveScene()` dereference also happens in `PLACE_*` modes and on Backspace.
**Fix:** Activate a default scene at the end of `setupManagers()` and start in a real mode (`SELECT`).
Return early from the mouse callback when `getActiveScene() == nullptr`. Replace the string mode with an
`enum class EditMode { Select, PlaceStationary, PlaceMoving, PointA, PointB }`.

### #2 🔴 Skybox writes the ID of the *previous frame's last object* into the stencil buffer
**Where:** `Src/Application.cpp:108-111`, `Src/Scene.cpp:97-109`
**Why:** `glStencilFunc` is only set inside `Scene::draw()`. `draw_skybox()` runs first, so it uses the
stencil reference left over from the previous frame's last object. In the **car** scene that object is
`controlPoint24` (ID 224), so every sky pixel gets stencil 224. Clicking the sky "grabs" control point 24,
and moving the mouse with the button held drags it.
**Fix:** Call `glStencilFunc(GL_ALWAYS, 0, 0xFF)` (or disable stencil writes with `glStencilMask(0x00)`)
before drawing the skybox.

### #3 🔴 The stencil buffer is never cleared
**Where:** `Src/Application.cpp:100`
**Why:** `glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)` has no `GL_STENCIL_BUFFER_BIT`. In scenes
without a skybox (triangle, solar system, clock forest, spheres), background pixels keep the IDs of objects
from *previously shown* scenes. Clicking an empty spot can select or drag an object that is not in this
scene at all.
**Fix:** `glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);`

### #4 🔴 Backspace on an object that is not in the active scene → `vector::erase(end())` (UB)
**Where:** `Src/Application.cpp:261-266`, `Src/Scene.cpp:30-33`
**Why:** Select a Shrek in eb408, switch to another scene, press Backspace. `Scene::removeObject` does
`objects.erase(std::find(...))`, and erasing `end()` is undefined behaviour (crash or memory corruption).
**Fix:** In `removeObject`: `if (it != objects.end()) objects.erase(it);`. Also clear `selectedObject`
when the scene changes.

### #5 🔴 Dragged control point is never released
**Where:** `Src/Application.cpp:16`, `:318-322`, `:380-382`, `:411-425`
**Why:** `movedControlPoint` is set when you click a control point but never reset to `nullptr` on mouse
release. After dragging once, every later left-button drag anywhere in the window (and in any scene) keeps
moving that control point.
**Fix:** Set `movedControlPoint = nullptr;` in the `GLFW_RELEASE` branch, and at the start of every new
press before picking.

### #6 🔴 Diagonal movement is normalised wrongly
**Where:** `Src/Application.cpp:152-155`
**Why:** `actualForwardSpeed /= sqrt(2)` but `actualRightSpeed /= 2`. Moving diagonally is slower sideways
than forward and the direction is skewed.
**Fix:** Build a direction vector and normalise it once:
`glm::vec3 move = forward * f + right * r; if (glm::length(move) > 0) move = glm::normalize(move) * cameraSpeed;`

### #7 🔴 Placing a moving Superman without first setting points A/B gives NaN
**Where:** `Src/Application.cpp:12-13`, `Src/CustomObjects/MovingSuperman.cpp:11`, `:34`, `:38`
**Why:** `pointA == pointB == (0,0,0)` by default (or if the user clicks the same spot twice), so
`glm::normalize(pointB - pointA)` divides by zero. Position and rotation become NaN and the object
disappears. With points closer than 0.01 apart it also flips direction every frame.
**Fix:** In `PLACE_MOVING`, refuse (print a message) when `glm::distance(pointA, pointB) < 0.01f`. Also guard
in the `MovingSuperman` constructor.

### #8 🔴 Object names/IDs collide after ~100 placements → use-after-free
**Where:** `Src/Application.cpp:8`, `:354`, `:365`, `Src/Managers/ObjectManager.cpp:53-56`
**Why:** Stationary Shreks are named `"shrek"+test`, moving Supermen `"shrek"+(test+100)`, and `test` grows
for both. Example: placing a moving one at `test=2` creates `"shrek102"`; later, at `test=102`, a
stationary Shrek is also named `"shrek102"`. `ObjectManager::addObject` silently replaces the map entry,
which **destroys** the old object while the scene still holds a raw pointer to it → crash.
The IDs also collide in the stencil: at `test ≥ 100` stationary IDs overlap the moving range, and at
`≥ 200` they are treated as control points. The stencil is 8-bit, so IDs > 255 are clamped to 255.
**Fix:** One monotonically increasing ID generator (or a free-list, see TODO #103). Store the ID→object
mapping in a separate `std::unordered_map<int, DrawableObject*>` instead of encoding the type in the number.
Make `addObject` use `emplace` and throw if the name exists. If you need more than 255 pickable objects,
render IDs into an integer color attachment (`GL_R32UI`) instead of the stencil.

### #9 🔴 Selection restores the wrong material
**Where:** `Src/Application.cpp:329-341`
**Why:** The "un-select" restores `"phong"` if `last_index > 100`, else `"shrek"`. Any other object type
(a future pickable object, or a Shrek whose ID went past 100, see #8) gets the wrong material back.
**Fix:** When selecting, store `{DrawableObject* obj, Material* originalMaterial}` and restore exactly that.

### #10 🔴 Toggling the flashlight is not uploaded unless something else notifies the scene
**Where:** `Src/Application.cpp:284-297`, `Src/Scene.cpp:112-120`
**Why:** The key handler sets `enabled`/`intensity` and `changed = true`, but does not call `notify()`.
The scene only re-reads lights in `updateObserver()`, which runs when *some* light notifies. It works in the
forest only because the fireflies notify every frame. In a scene with only static lights the toggle would
do nothing until the camera moves.
**Fix:** Add `Light::setEnabled(bool)` / `setIntensity(float)` that set the value and call `changed = true; notify();`.
Make the fields private.

### #11 🔴 `glEnable(GL_ALPHA)` is invalid
**Where:** `Src/Application.cpp:71`
**Why:** `GL_ALPHA` is a pixel format, not a capability, so this raises `GL_INVALID_ENUM` and does nothing.
You probably meant blending.
**Fix:** Remove it, or use `glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);` if
blending is wanted (the textured shader uses `discard` anyway).

### #12 🔴 Closed race track loses its closure when edited
**Where:** `Src/Managers/ObjectManager.cpp:497`, `Src/Helpers/SplineCurve.cpp:94-137` (esp. `:115-117`)
**Why:** The loop is "closed" by creating a **second, independent** `Translate` at `trackJoints[0]` for
point 24. Dragging joint 0 does not move point 24, so the track opens. Dragging handle 1 or 23 does not
mirror the opposite handle, because `onPointMoved` treats indices 0 and last as open ends. The two control
spheres also overlap, so picking always gets the one drawn last (24).
**Fix:** Add a `bool closed` to `SplineCurve`. When it is closed, use the **same** `TransformComponent*` for the
first and last point (or keep only `3k` points and index modulo `3k`), and treat index `0`'s opposite
handle as `last-1`. Draw only one control sphere for the shared joint.

### #13 🔴 `TransformComposite` index check is wrong for empty composites
**Where:** `Src/Helpers/Transforms/TransformComposite.cpp:23`, `:36`, `:49`, `:62`
**Why:** `index > transformations.size() - 1`: if `size()==0`, `size()-1` wraps to `SIZE_MAX`, the check
passes, and `transformations[index]` reads out of bounds. Negative indexes only "work" by accident
(int → huge size_t).
**Fix:** `if (index < 0 || static_cast<size_t>(index) >= transformations.size()) throw …;`, or just use
`transformations.at(index)`.

### #14 🔴 `SplineCurve` shadows `Curve::pointTransforms`
**Where:** `Src/Helpers/SplineCurve.h:39` vs `Src/Helpers/Curve.h:12`
**Why:** `SplineCurve` declares its own `pointTransforms`, so the base member stays empty for splines. Any
code in `Curve` that uses `pointTransforms` would silently see an empty vector.
**Fix:** Delete the member from `SplineCurve` and use the inherited one, or (better) remove it from `Curve`
since `Curve` itself never uses it.

### #15 🔴 Exceptions can be thrown through GLFW (C code)
**Where:** `Src/Application.cpp:167-181` (all `*CallbackCaller`) and everything they call
(`getObject`, `getLight`, `getScene` throw)
**Why:** `main`'s `try/catch` does not protect callbacks. They are invoked from inside `glfwPollEvents()`,
which is C, and unwinding a C++ exception through C frames is undefined behaviour (usually `std::terminate`).
Example: a stale stencil value (#3) makes `getObject("shrek"+id)` throw for an ID that does not exist.
**Fix:** Wrap the body of each `*CallbackCaller` in `try { … } catch (const std::exception& e) { std::cerr << e.what(); }`.

### #16 🔴 Reading pixels from the back buffer after `SwapBuffers`
**Where:** `Src/Application.cpp:115-116` + `:312-314`
**Why:** Mouse callbacks run inside `glfwPollEvents()`, which is called *after* `glfwSwapBuffers()`.
After a swap the back buffer's content is **undefined** by the spec. It works on most desktop drivers today,
but can return garbage on others (Wayland/Mesa with buffer age, some laptops).
**Fix:** Only record the click in the callback (`pendingClick = {x, y}`), and do the `glReadPixels` in the
main loop *after drawing and before* `glfwSwapBuffers`.

### #17 🔴 Mouse coordinates vs framebuffer coordinates (HiDPI / fractional scaling)
**Where:** `Src/Application.cpp:44-47`, `:307-310`, `:432-438`
**Why:** The cursor position is in *screen coordinates*. `windowResolutionX/Y` is first set from the
*window* size, but in the resize callback from the *framebuffer* size. On a scaled display (common on
Fedora/GNOME Wayland) these differ, so picking and `unProject` read the wrong pixel.
**Fix:** Keep both sizes. Convert the cursor with `fbX = x * fbWidth / winWidth` before `glReadPixels`, and use
`glfwGetFramebufferSize` at init.

### #18 🟠 WASD velocity can drift ("stuck key")
**Where:** `Src/Application.cpp:235-259`
**Why:** Speed is accumulated with `+=` on press and `-=` on release. A release without a matching press
(key held while the app starts, window focus change, key-repeat oddities) leaves the camera moving forever.
**Fix:** Each frame, poll the state instead: `forward = (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) - (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS);`.

### #19 🟠 First mouse-look event jumps
**Where:** `Src/Application.h:56-57`, `Src/Application.cpp:393-394`
**Why:** `lastCursorX/Y` start at `-1`. If the right button is down on the very first move event, the offset is
huge and the camera snaps. A smaller version also happens every time the cursor re-enters the window.
**Fix:** Initialise from `glfwGetCursorPos` after creating the window, or ignore the first event
(`bool firstMouse`).

### #20 🟠 Frame-rate dependent animation
**Where:** `Src/CustomObjects/Sun.cpp:28`, `Earth.cpp:46`, `:50`, `Moon.cpp:49`
**Why:** Angles grow by a fixed amount *per frame* (`+= 0.8f`, `+= 20.0f`, …), so the solar system runs
2.4× faster on a 144 Hz monitor than on 60 Hz. Other objects already use `deltaTime`.
**Fix:** `angle += degreesPerSecond * dt;`

### #21 🟠 Angles grow without bound → float precision loss
**Where:** `Sun.cpp:28`, `Earth.cpp:46`, `:50`, `Moon.cpp:49`, `Triangle.cpp:23`, `TriangleSwtiched.cpp:21`,
`Wheel.cpp:24`, `Rotate::modifyRotate` with `offset == true`
**Why:** A `float` loses sub-degree precision once it is around 10⁵ – 10⁶. The wheel turns about 840°/s,
which gets there in a few minutes to hours, after which the rotation becomes visibly jerky.
**Fix:** `angle = std::fmod(angle + delta, 360.0f);`

### #22 🟠 Firefly random range is asymmetric
**Where:** `Src/CustomObjects/Firefly.cpp:28`, `:30`
**Why:** `(rand() % 3000 - 1600) / 100.0f` gives −16 … +13.99. This is almost certainly meant to be `- 1500`
(−15 … +15), so the fireflies drift towards −X/−Z.
**Fix:** `- 1500`, or better use `<random>` with `std::uniform_real_distribution<float>(-15, 15)` (#88).

---

## 3. Architecture / design problems

### #23 🟡 Global mutable state in `Application.cpp`
**Where:** `Src/Application.cpp:8-16`
**Why:** `test`, `last_index`, `last`, `selectedObject`, `pointA`, `pointB`, `mode` and `movedControlPoint`
are file-level globals. They are part of the editor state, outlive scenes, and are invisible in the class interface.
**Fix:** Move them into an `EditorTool` class owned by `Application` (or private members), see TODO #101.

### #24 🟡 `Application` is a god class
**Where:** `Src/Application.cpp` (whole file)
**Why:** Window, main loop, camera controller, picking, placing, dragging, light toggling and scene switching
are all in one class. It is hard to test and to change one thing without touching the rest.
**Fix:** Split it into `Window` (GLFW, sizes, callbacks), `CameraController` (WASD + mouse look, `update(dt)`),
`EditorTool` (selection/placement/dragging) and `Renderer` (frame clear, skybox, scene draw). `Application`
then only wires them together.

### #25 🟡 Singleton used as a service locator
**Where:** `Src/Camera.cpp:14`, `Car.cpp:38`, `Firefly.cpp:42`, `Reflector.cpp:36`, `Triangle.cpp:23`,
`TriangleSwtiched.cpp:21`, `Wheel.cpp:24`, `MovingSuperman.cpp:52`
**Why:** Hidden dependencies make it impossible to have two windows/cameras and couple low-level classes
to `Application.h`, which includes *every* manager. That is slow to compile and causes circular-include risk.
**Fix:** `virtual void update(float dt)` in `SceneObject`, and `Camera::setAspect(float)` called from the
resize handler (the camera already observes `Application`, so it can receive the aspect there).

### #26 🟡 The singleton is leaked and never shut down
**Where:** `Src/Application.cpp:18-24`, `Src/Main.cpp`
**Why:** `new Application()` is never deleted, `glfwDestroyWindow`/`glfwTerminate` are never called, and no
GL object is ever freed. Static GL objects (`Material::getDefaultTexture`,
`DrawableObject::getIdentityInstanceVbo`) are destroyed after `main` returns. Once you add proper cleanup,
`~Texture` will call `glDeleteTextures` *after* the context is gone.
**Fix:** Use a function-local static (`static Application app; return app;`) or a `unique_ptr`, add a
`shutdown()` that clears managers *then* destroys the window and calls `glfwTerminate`. Move the
default texture/identity VBO into a manager so they are destroyed in the right order.

### #27 🟡 Manager construction by assignment, raw pointers between siblings
**Where:** `Src/Application.cpp:26-35`, `Src/Application.h:59-64`
**Why:** Managers are default-constructed and then *reassigned* with pointers to sibling members. Their
default constructors leave the pointers **uninitialised** (`ObjectManager.h:29-30`, `SceneManager.h:21-23`,
`MaterialManager.h:21-22`). The member declaration order (`sceneManager` first) is the opposite of the
dependency order, so destruction order is also wrong (`materialManager` dies before `objectManager`, whose
objects point to materials).
**Fix:** Declare members in dependency order (`model, shader, texture, material, object, scene`) and build
them in the constructor **initializer list**. Delete the default constructors, or initialise the pointers to
`nullptr`. Mark the managers non-copyable.

### #28 🟡 No ownership of `TransformComponent`s, so everything leaks
**Where:** every `new Translate/Rotate/Scale/TransformComposite` (≈ 80 call sites, e.g.
`ObjectManager.cpp:77-80`, `:165-243`, `:404-423`, all `CustomObjects/*.cpp`). `SceneObject::transform`,
`TransformComposite::transformations`, `Curve::pointTransforms` are all raw.
**Why:** Memory leaks (around 20,000 small allocations at startup). Because transforms are shared (car ↔
wheel ↔ lights), a simple `delete` in a destructor would double-free.
**Fix:** `std::shared_ptr<TransformComponent>` everywhere, *or* a scene-graph design where each object owns
its local transform and only *refers* to a parent (see Big picture #1).

### #29 🟡 "Fat" `TransformComponent` interface with magic indices
**Where:** `Src/Helpers/Transforms/TransformComponent.h:18-27`, `TransformComponent.cpp:7-29`; callers like
`Application.cpp:158-159`, `:407-408`, `:424`, `Car.cpp:20`, `:32-35`, `Reflector.cpp:43-44`, `Firefly.cpp:39`
**Why:** Every transform type has methods that only make sense for one subtype and throw at runtime
(Liskov violation). Callers rely on the order the composite was built in (`modifyRotate(2, …)` = "pitch").
Adding one transform at the front breaks all callers, and the compiler cannot help.
**Fix:** Keep **typed pointers** to the parts you want to animate (like `Earth`/`Triangle`/`Wheel` already do:
`Rotate* yaw; yaw->modifyRotate(...)`) and remove the index-based virtuals and `getComposite`. Or
replace the composite with a `Transform { vec3 position; quat rotation; vec3 scale; Transform* parent; }`.

### #30 🟡 Composite does not forward child changes / no dirty propagation
**Where:** `Src/Helpers/Transforms/TransformComposite.cpp:9-12`, `:14-20`
**Why:** Modifying a child directly (as `Earth`, `Moon`, `Sun`, `Triangle`, `Wheel`, `MovingSuperman` do)
does not notify the composite's observers. This is why lights have to attach to `getComposite(0)`
(`ObjectManager.cpp:547`, `:557`, `:565`, `:572`) instead of their own transform. If an
`InstancedDrawableObject` instance used child-level animation, its matrix buffer would never update.
**Fix:** In `add()`, call `transform->attach(this)`, and make `TransformComposite` an `Observer` whose
`updateObserver()` sets `dirty = true; notify();`. Then lights can just attach to their own transform.

### #31 🟡 Camera ↔ ShaderProgram coupling
**Where:** `Src/ShaderProgram.cpp:69-79`, `Src/DrawableObject.cpp:21-23`, `Src/Scene.cpp:25-27`, `:56-63`,
`Application.cpp:336-339`
**Why:** A shader program can only follow one camera. It is attached to cameras forever (never detached), and
every material change has to call `setCamera` again by hand. Every camera move uploads 3 uniforms to
*every* attached program (with program switches, #50).
**Fix:** A `CameraBuffer` UBO (`mat4 view; mat4 projection; vec4 cameraPosition;`) at binding 1, uploaded
once per frame by the scene/renderer. Every shader declares the block. Remove
`setCamera`/`updateObserver` from `ShaderProgram`.

### #32 🟡 Scene content split across `ObjectManager` and `SceneManager` with string glue
**Where:** `Src/Managers/ObjectManager.cpp:71-598`, `Src/Managers/SceneManager.cpp:36-193`
**Why:** Counts are duplicated as literals: 20 fireflies (`ObjectManager:377` ↔ `SceneManager:130`),
8 reflectors (`:442` ↔ `:147`), 4 eb408 lights (`:350-358` ↔ `:105`), 4 wheels (`:577-597` ↔ `:173`),
25 control points (`:500` ↔ `:177`). Change one and you get an exception at startup (or silently missing objects).
All objects of all scenes are created up front even if a scene is never visited.
**Fix:** One function or class per scene that both creates the objects and adds them to the scene
(`ForestScene::build(...)`). Keep the counts in one place, use the returned pointers directly instead of
re-fetching by name, and optionally build lazily on first activation.

### #33 🟡 Two 500-line setup functions
**Where:** `ObjectManager::setupObjects` (`:71-598`), `SceneManager::setupScenes` (`:36-193`)
**Why:** They are hard to read and navigate, and merge conflicts are likely.
**Fix:** Split them per scene (see #32). Extract helpers such as `randomTransforms(count, range, scaleMin,
scaleMax, extraRotation)`, which would replace the 5 nearly identical loops at `:164-243` and `:404-423`.

### #34 🟡 Light ↔ scene / light ↔ transform wiring is manual and scattered
**Where:** `ObjectManager.cpp:384-385`, `:458-459`, `:547`, `:557`, `:565`, `:572`;
`SceneManager.cpp:133`, `:137-145`, `:152`, `:182-189`
**Why:** For a moving light you must remember both `light->getTransform()->attach(light)` (sometimes done in
ObjectManager, sometimes in SceneManager) and `light->attach(scene)`. Forgetting either means the light never
moves on the GPU, with no error.
**Fix:** Override `setTransform` in `Light` (detach from the old transform, attach to the new one) and make
`Scene::addLight` call `light->attach(this)` (with `detach` on removal and in the destructor).

### #35 🟡 Observer pattern: no context, no lifetime management
**Where:** `Src/Helpers/Observer.h`, `Src/Helpers/Subject.h/.cpp`
**Why:**
- `updateObserver()` has no parameter, so `SplineCurve` must diff all cached positions to find which point moved
  (`SplineCurve.cpp:139-154`), and `Scene` loops over all lights (`Scene.cpp:112-120`).
- Neither `Observer` nor `Subject` has a virtual destructor, and nobody detaches on destruction → dangling
  observers.
- `notify()` iterates the vector by range-for. If an observer attaches or detaches during notification, the
  iterator is invalidated (UB).
- `updateObserver` has an empty default body instead of being pure virtual, so forgetting to override it
  compiles silently.
- `attach/detach/notify` are `virtual` without any override.
**Fix:** `virtual void updateObserver(Subject* source) = 0;`, `virtual ~Observer() = default;`,
`virtual ~Subject()`. Iterate over a copy in `notify()`. Detach in the observers' destructors
(`InstancedDrawableObject` already does).

### #36 🟡 `Light` and `Scene`: public mutable flags
**Where:** `Src/Light.h:26-32`, `Src/Scene.h:15`
**Why:** `changed`, `enabled`, `intensity`, `skybox` are public, so callers can change state without
notifying (that caused #10).
**Fix:** Private fields with setters that notify. Add `Scene::setSkybox(DrawableObject*)`, which also sets
the camera on it (today the skybox only gets a camera if it is assigned *before* `setActiveCamera`, see #67).

### #37 🟡 `Material` mixes public fields and getters
**Where:** `Src/Materials/Material.h:21-29`, `Src/CustomObjects/Clock.cpp:39-41`
**Why:** `shaderProgram` is public *and* has `getShaderProgram()`. `Clock` uses the field and others use the
getter. The two constructors cannot set texture and color together.
**Fix:** Make `shaderProgram` private. Use a single constructor with a builder or a
`MaterialParams { texture, diffuseColor, shininess, ambient, uvScale }` struct.

### #38 🟡 `Clock` sets uniforms in `update()` on a shared shader
**Where:** `Src/CustomObjects/Clock.cpp:39-41`
**Why:** Per-object uniforms are set at update time on a program shared by both clocks. It only works because
both show the same time. Any per-clock difference (time zones, stopped clock) would show the last one for both.
**Fix:** Override `draw()` in `Clock`, set the three matrices there, then call `DrawableObject::draw()`.

### #39 🟡 `Moon` duplicates Earth's whole transform chain and depends on update order
**Where:** `Src/CustomObjects/Moon.cpp:12-41`, `:45-47`
**Why:** The Earth orbit chain is rebuilt by hand. `Moon::update` reads `earth->orbit_rotation_angle`, so it is
correct only because the Earth is added to the scene before the Moon. Otherwise it lags one frame.
**Fix:** Expose Earth's "orbit frame" transform (without the Earth's own spin/scale) and add it as the first
child of the Moon's composite, just like the wheels use the car transform. Then `Moon::update` only rotates
its own orbit.

### #40 🟡 `CubicBezierCurve` duplicates `SplineCurve`
**Where:** `Src/Helpers/CubicBezierCurve.*` vs `Src/Helpers/SplineCurve.*`
**Why:** Same basis matrix, value/derivative code and observer logic. A one-segment `SplineCurve` *is* a cubic
Bézier curve (the TODO at `CubicBezierCurve.cpp:28` says so).
**Fix:** Delete `CubicBezierCurve`. Use `SplineCurve(1, points, Continuity::C0)` in `Firefly` and add
`TransformComponent* getPoint(int)` to `SplineCurve`. The basis matrix can be a `static const glm::mat4` in a
`.cpp` file.

### #41 🟡 Vertex layout is implicit and mixed
**Where:** `Src/Managers/ModelManager.cpp:45-48`, `:76-104`; shaders `pos_color_normal.vert` (pos, color,
normal) vs `clock.vert`/`tree.vert`/`tree2.vert`/`bush.vert` (pos, **normal, color**)
**Why:** The same `three = {3,3,3}` is used for models with different attribute orders. The material/shader
must "just know", and errors only show as wrong colors.
**Fix:** `enum class VertexLayout { Pos, PosColor, PosColorNormal, PosNormalColor, PosNormalUv }`. Store it
in `Model`, let each `ShaderProgram`/`Material` declare what it expects, and `assert` they match in
`Scene::addObject` or `DrawableObject`'s constructor.

### #42 🟡 `CurveModel` mixes model data and curve logic
**Where:** `Src/CurveModel.h/.cpp`
**Why:** A `Model` is supposed to be shareable static geometry. This one samples a curve and re-uploads every
draw. It also holds a non-owning `Curve*` that is leaked in `ObjectManager.cpp:512`.
**Fix:** Make it a `CurveObject : DrawableObject, Observer` that owns a dynamic `Model` and re-samples only
when the curve notifies (the curve would need to be a `Subject`). See also #53.

### #43 🟡 `Triangle` and `TriangleSwitched` are the same class
**Where:** `Src/CustomObjects/Triangle.*`, `TriangleSwitched.h`, `TriangleSwtiched.cpp`
**Why:** The only difference is the order of `Translate` and `Rotate`.
**Fix:** One class `RotatingObject(model, material, bool rotateAroundOrigin)`, or build the transform outside
and pass it in.

### #44 🟡 `Car` speed and wheel speed are defined separately
**Where:** `Src/CustomObjects/Car.cpp:37` (`speed = 5.0`), `Src/Managers/ObjectManager.cpp:575-576` (`carSpeed = 5.0f`)
**Why:** Change one and the wheels slip visibly.
**Fix:** Pass `speed` into `Car`'s constructor. Give `Wheel` a pointer to the car (or a `float*` speed source)
and compute `angle += degrees(car->speed / radius) * dt`, so the wheels also stop when the car stops.

### #45 🟡 Lights UBO is a static shared by all scenes
**Where:** `Src/Scene.h:40`, `Src/Scene.cpp:8-13`
**Why:** It works because only the active scene uploads, but it is hidden global state. `GLuint lightsUbo = -1`
relies on unsigned wrap-around, and it is never deleted.
**Fix:** Move the UBO to a `Renderer`/`LightManager` that owns it. The scene only fills a CPU array, and the
renderer uploads it when the scene is drawn.

### #46 🟡 `Scene::shaderPrograms` only collects programs at `addObject` time
**Where:** `Src/Scene.cpp:19-23`, `:71-76`
**Why:** When an object's material is changed later (selection), the new program is not registered, so
`numberOfLights` is not set for it in this scene. It keeps the value from whichever scene set it last.
**Fix:** Each frame, set `numberOfLights` in `Material::use()` (cheap with cached locations), or rebuild the
list in `setupLights()` from the current objects' materials.

### #47 🟡 `MAX_LIGHTS` defined in 3 places
**Where:** `Src/config.h:6`, `Assets/shaders/blinn_phong_texture.frag:2`, `blinn_phong_vertex_color.frag:2`
**Why:** Change one and the UBO layout mismatches the shader, which silently reads garbage.
**Fix:** When loading a shader, insert `#define MAX_LIGHTS N` after the `#version` line from the C++
constant. In C++ use `const int MAX_LIGHTS = 30;` instead of the macro.

### #48 🟡 Editor ID scheme encodes type in numeric ranges
**Where:** `Src/Application.cpp:318`, `:324`, `:330`, `:365`; `ObjectManager.cpp:504`
**Why:** `≥200` means control point, `>100` means moving Superman, otherwise Shrek. Combined with the 8-bit
stencil this is fragile (#8).
**Fix:** Keep an `std::unordered_map<int, DrawableObject*> pickables` with an ID allocator and a `kind` /
`isDraggable` flag on the object.

---

## 4. Performance

### #49 🔵 `TransformComposite::getMatrix()` recomputes the whole chain on every call
**Where:** `Src/Helpers/Transforms/TransformComposite.cpp:14-20`
**Why:** It is called many times per frame for the same object: draw, `Light::toGLLight`, `getPosition`, and
`Camera::getViewMatrix`, which calls it twice. Wheel and light composites contain the car composite, so it is
evaluated again for each of them.
**Fix:** Cache `matrix` + `bool dirty`, recompute only when dirty, and set dirty when a child notifies (needs #30).

### #50 🔵 Every uniform set switches the program and looks up the location by string
**Where:** `Src/ShaderProgram.cpp:18-53`, used by `DrawableObject::draw` (`:26`) and `Material::use` (`:22-26`)
**Why:** Per draw call: 6 × (`glUseProgram` + `glGetUniformLocation` + `glUniform*` + `glUseProgram(0)`), then
`glUseProgram` again, and `glUseProgram(0)` after the draw. String lookups in the driver are slow.
**Fix:** Cache locations (`std::unordered_map<std::string, GLint>`, or look them up once after linking).
Bind the program once in `Material::use()` and set uniforms while it is bound. Or use `glProgramUniform*`
(GL 4.1), which does not need binding. Remove the `glUseProgram(0)` calls.

### #51 🔵 Camera is "moved" every frame even when standing still
**Where:** `Src/Application.cpp:158-159`
**Why:** `modifyTranslate(..., 0 vector)` is called twice per frame regardless of input. Each call notifies the
camera → all attached shader programs re-upload view/projection/position (with #50 overhead). It also notifies
the flashlight → the forest scene marks lights changed → the UBO is re-uploaded every frame.
**Fix:** Skip when `forwardSpeed == 0 && rightSpeed == 0`. Combine both translations into one call.

### #52 🔵 `Scene::updateObserver` scans all lights on every notification
**Where:** `Src/Scene.cpp:112-120`
**Why:** In the forest, 20 fireflies + 8 reflectors notify every frame, and each notification loops over
29 lights (O(n²)). The car notifies 3× per frame (`Car.cpp:32-35`), so each car light is processed 3× too.
**Fix:** In `updateObserver` only set `lightsDirty = true`. In `draw()`, once per frame, rebuild entries for
lights whose `changed` flag is set (or pass the source to the observer, #35).

### #53 🔵 `CurveModel` resamples and re-uploads every frame
**Where:** `Src/CurveModel.cpp:15-32`
**Why:** 200 curve evaluations + `glBufferSubData` every frame, although the curve only changes while a
control point is dragged. The buffer is created as `GL_STATIC_DRAW` (in `Model`), which is the wrong hint for
data that is updated.
**Fix:** Use a dirty flag set by the curve's notification, and pass `GL_DYNAMIC_DRAW` through a `Model`
constructor parameter.

### #54 🔵 Instance attribute pointers set on every draw
**Where:** `Src/Model.cpp:49-55`
**Why:** 12 GL calls per draw. The comment explains why (shared VAO), so it is correct but slow.
**Fix:** GL 4.3 *separate attribute format*: set up attributes 3-6 once with `glVertexAttribFormat` /
`glVertexAttribBinding(…, 1)`, then per draw only `glBindVertexBuffer(1, instanceVbo, 0, sizeof(mat4))`.
Alternatively, give each `DrawableObject` its own VAO.

### #55 🔵 `InstancedDrawableObject::updateMatrices` reallocates the buffer
**Where:** `Src/InstancedDrawableObject.cpp:28-36`
**Why:** `glBufferData` on every change reallocates GPU memory, though the instance count never changes.
**Fix:** Allocate once in the constructor, then use `glBufferSubData`.

### #56 🔵 Skybox drawn first with full overdraw, then depth clear
**Where:** `Src/Application.cpp:108-111`
**Why:** The whole screen is shaded twice, and an extra clear is needed.
**Fix:** Draw the skybox **last** with `glDepthFunc(GL_LEQUAL)` and `gl_Position = (proj * view * pos).xyww`
in `skybox.vert`. This also fixes #2 if the stencil is disabled for it.

### #57 🔵 Map lookups by string every frame / every mouse move
**Where:** `Src/Application.cpp:141`, `:397`, `:412`, `:285-295`
**Why:** `objectManager.getCamera("main")` and `getLight("flashlight")` (7× in one key press) do a
`std::map<std::string>` lookup each time.
**Fix:** Cache the pointers once after `setupManagers()`.

### #58 🔵 `Material::use()` sets 5 uniforms + binds a texture per draw, even when unchanged
**Where:** `Src/Materials/Material.cpp:21-31`
**Why:** The same material is used by many objects in sequence (e.g. 4 spheres, 20 fireflies).
**Fix:** Remember the last used material in the renderer and skip `use()` if it is identical. Sorting draw
calls by material is the next step.

### #59 🔵 Vertex data compiled into the binary
**Where:** `Src/Managers/ModelManager.cpp:4-27` (headers like `rocket.h` have 105k lines)
**Why:** Huge compile time for `ModelManager.cpp`, a huge executable, and every edit of a model means recompiling.
**Fix:** Load `.obj` at runtime (e.g. `tinyobjloader` or Assimp; the ZPG course allows Assimp).

### #60 🔵 `std::map` where `std::unordered_map` fits
**Where:** all managers (`std::map<std::string, …>`)
**Why:** O(log n) string comparisons. Minor here, but `unordered_map` is the natural choice for lookup by name.
**Fix:** Switch to `std::unordered_map`.

---

## 5. Error handling & robustness

### #61 🟠 Mixed error strategies
**Where:** `Application.cpp:40-51` (`exit`), `:57-60` (`return -1`, ignored in `Main.cpp:9`),
`ShaderProgram.cpp:89`, `:97`, `:118` (`exit(EXIT_FAILURE)`, `exit(-1)`, `exit(1)`), `Scene.cpp:49-52`
(`printf` + `exit`), everything else throws.
**Why:** `exit()` skips destructors and the `catch` in `main`. A failed GLAD init returns -1, the caller
continues, and the first GL call crashes.
**Fix:** Throw `std::runtime_error` everywhere and let `main` catch it. `init()` should return `void` and throw.

### #62 🟠 Shader program link status is never checked
**Where:** `Src/ShaderProgram.cpp:10-13`
**Why:** A linker error (mismatched `in`/`out` between vertex and fragment shader) gives a black or invisible
object with no message.
**Fix:** `glGetProgramiv(program, GL_LINK_STATUS, &ok)` → `glGetProgramInfoLog` → throw.
Include the file names in the compile and link error messages.

### #63 🟠 Shaders never deleted, program never deleted, class copyable
**Where:** `Src/ShaderProgram.cpp:6-14`, `ShaderProgram.h:23-27`
**Why:** The shader objects stay alive after linking (leak). There is no destructor, so the program leaks.
If a destructor is added without deleting copy, copies would double-delete.
**Fix:** `glDetachShader` + `glDeleteShader` after linking (make `vertexShader`/`fragmentShader` locals),
`~ShaderProgram() { glDeleteProgram(id); }`, and `ShaderProgram(const ShaderProgram&) = delete;`.

### #64 🟠 `Model` leaks VAO/VBO and is copyable
**Where:** `Src/Model.h/.cpp`
**Why:** There is no destructor. `addModel("sphere")` is called twice (#118), so the first sphere's GPU buffers
are already leaked at startup.
**Fix:** A destructor with `glDeleteVertexArrays`/`glDeleteBuffers`, with copy deleted (or move implemented).

### #65 🟠 `ShaderProgram::camera` is uninitialised
**Where:** `Src/ShaderProgram.h:23`
**Why:** Any `updateObserver()` before `setCamera()` dereferences garbage.
**Fix:** `Camera* camera = nullptr;` and a null check (or remove it entirely, see #31).

### #66 🟠 No OpenGL context hints and no debug output
**Where:** `Src/Application.cpp:44`
**Why:** No `glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3)` etc., so you get whatever the driver gives.
Errors like #11 are invisible.
**Fix:** Request 3.3 core (or 4.3 if you want #54), and in debug builds enable
`glDebugMessageCallback` (GL 4.3 / `KHR_debug`) to print GL errors.

### #67 🟠 Skybox only gets a camera if assigned before `setActiveCamera`
**Where:** `Src/Scene.cpp:56-63`, `SceneManager.cpp:109-110`, `:124-125`, `:191-192`
**Why:** The order of two lines in `setupScenes` decides whether the skybox has a valid view matrix.
**Fix:** `Scene::setSkybox()` that calls `skybox->setCamera(activeCamera)` when a camera exists (or the camera UBO from #31).

### #68 🟠 Division by curve speed can blow up
**Where:** `Src/CustomObjects/Car.cpp:38`, `Firefly.cpp:42`
**Why:** If the derivative is zero (zero-length handle, or degenerate random points), `t` becomes `inf`/`NaN`.
`NaN` passes neither `t >= 1` nor `t < 0`, so a firefly with `t = NaN` stays NaN forever.
`getDirection` normalises a zero vector → NaN rotation for the car.
**Fix:** `t += speed * dt / std::max(curve->getSpeed(t), 1e-4f);`. Guard `getDirection` against zero length.

### #69 🟠 `Curve::getValue` throws in per-frame code
**Where:** `Src/Helpers/Curve.cpp:6-15`, `SplineCurve.cpp:169-178`
**Why:** A floating-point `t` that is a tiny bit outside the range (e.g. `1.0000001`) throws during rendering
and kills the app.
**Fix:** Clamp `t` instead of throwing (or `assert` in debug only).

### #70 🟠 `Scene::addLight` silently drops lights beyond `MAX_LIGHTS`
**Where:** `Src/Scene.cpp:40`
**Why:** The forest already uses 29 of 30. One more firefly and a light disappears without any message.
**Fix:** Throw, or at least print a warning.

---

## 6. Code quality, naming, consistency

### #71 ⚪ `includer.h` – "include everything everywhere"
**Where:** `Src/includer.h`, included by almost every header
**Why:** Every TU parses GLFW, glad, glm, `<iostream>`, `<fstream>`, `<map>`, `stb_image.h`… Dependencies are
hidden (e.g. `Application.cpp` uses `std::clamp`/`std::fmod` without including anything), so compiles are slow.
**Fix:** Include what you use in each file. If you want speed, use CMake's `target_precompile_headers`
instead of a manual mega-header.

### #72 ⚪ Include paths are inconsistent and some only work by accident
**Where:** e.g. `ShaderProgram.h:7` (`"../Helpers/Observer.h"` from `Src/` resolves only through the
`Src/CustomObjects` include dir), `Texture.h:6` (`"../includer.h"`), `ObjectManager.cpp:5-9` (`"Car.h"`
without folder) vs `:12-21` (`"../CustomObjects/…"`), `Car.h:7` (`"Helpers/SplineCurve.h"`), `TriangleSwitched.h:7` (`"../Materials//Material.h"`)
**Why:** CMake adds *every* subfolder to the include path, so any spelling works until a name collides.
The Visual Studio project may not resolve the same way.
**Fix:** Keep only `Src/` as include root and always write `#include "Helpers/Transforms/Rotate.h"`.

### #73 ⚪ Misleading / copy-pasted include guards
**Where:** `Application.h:3` (`EASY_GL_H`), `DrawableObject.h:3` (`GAME_OBJECT_H`), `Rotate.h:3`
(`ROTATION_H`), `TransformComposite.h:3` (`COMPOSITE_TRANSFORM_H`), `includer.h` (`GL_INCLUDER`)
**Fix:** Use `#pragma once` everywhere, or guards that match the file names.

### #74 ⚪ Two constructors where a default argument would do
**Where:** `DrawableObject.cpp:5-14`, `Light.cpp:5-21` (4 constructors)
**Fix:** `DrawableObject(Model*, Material*, int id = -1);` and
`Light(LightType, glm::vec3 color = glm::vec3(1), float intensity = 1.0f);` (with an extra overload only for `(type, float)` if wanted).

### #75 ⚪ Mixed naming conventions
**Where:** `snake_case` members (`axis_tilt_angle`, `orbit_rotation_transform`, `y_rotate_angle`,
`rotate_angle`, `tree_randomX`, `firefly_light`, `draw_skybox`, `triangle_switched`, `solar_system`) vs
`camelCase` everywhere else
**Fix:** Pick camelCase (what the newer code uses) and rename.

### #76 ⚪ Misleading names
- `Triangle::y_rotate_transform` / `TriangleSwitched::y_rotation_transform` rotate around **Z** (`Triangle.cpp:15`, `TriangleSwtiched.cpp:12`).
- `test` (`Application.cpp:8`) is the next object ID → `nextObjectId`.
- `last` / `last_index` → `previousSelectionName` / `previousSelectionId`.
- `index` (`Application.cpp:305`) is the object ID from the stencil (see TODO #102).
- `getComposite` local variable named `scale` (`TransformComposite.cpp:66`).
- `returnValue` / `returnDerivative` → `evaluate` / `evaluateDerivative`.
- `one/two/three/tex` (`ModelManager.cpp:45-48`) → `LAYOUT_POS`, `LAYOUT_POS_COLOR`, …
- `textureUnitID` uniform is a sampler unit, not a texture ID.
- `spotySize` in shaders vs `spotSize` in C++.
- `porshe` → `porsche`.
- `TriangleSwtiched.cpp` filename typo (should be `TriangleSwitched.cpp`).
- `glad.cpp` also contains the `stb_image` implementation → move it to `stb_image.cpp`.

### #77 ⚪ Inconsistent `setTransform` vs direct field assignment
**Where:** `Firefly.cpp:15`, `Triangle.cpp:18`, `TriangleSwtiched.cpp:17`, `Wheel.cpp:20` use `this->transform = t;`;
others use `setTransform(t)`.
**Why:** Once `setTransform` does more (e.g. attach/detach as in #34), the direct assignments will skip it.
**Fix:** Always use `setTransform`.

### #78 ⚪ `const` methods that are not really const / non-const ones that could be
- `DrawableObject::setCamera(...) const` mutates the shader program (`DrawableObject.h:17`).
- `Scene::updateGameObjects() const` / `startGameObjects() const` mutate the objects.
- `Curve::getSpeed/getDirection/getValue`, `SplineCurve::getSegmentCount`, `TransformComponent::getMatrix/getPosition` should be `const`.

### #79 ⚪ `dynamic_cast` right after creating the object
**Where:** `ObjectManager.cpp:117`, `:123-124`, `:378`
**Fix:** `auto sun = std::make_unique<Sun>(…); Sun* sunPtr = sun.get(); addObject("sun", std::move(sun));`,
or make `addObject` a template that returns `T*`.

### #80 ⚪ `MovingSuperman` constructor sets members twice
**Where:** `Src/CustomObjects/MovingSuperman.cpp:7-10`
**Why:** `pointA`/`pointB` are set in the initializer list and assigned again in the body.
**Fix:** Remove lines 9-10 and initialise `currentPos` in the list too.

### #81 ⚪ Mixed tabs and spaces
**Where:** `MovingSuperman.cpp:16-27`, `:31-54` (spaces) vs the rest (tabs); `SplineCurve.cpp` uses 5-space indentation;
the transform files use 4 spaces.
**Fix:** Add a `.clang-format` / `.editorconfig` and reformat.

### #82 ⚪ `Model` stores `stride` but only uses it in the constructor; `byteOffset` is `long`; size cast to `int`
**Where:** `Src/Model.cpp:12`, `:22-40`
**Fix:** Make `stride` a local, use `GLsizeiptr` / `std::size_t`, and check `size_bytes() % stride == 0`.

### #83 ⚪ Redundant `glBindBuffer` in `Model` constructor
**Where:** `Src/Model.cpp:38`
**Fix:** Remove it, and unbind the VAO at the end (`glBindVertexArray(0)`) so later code cannot change it by accident.

### #84 ⚪ `glUseProgram(0)` after each draw
**Where:** `Src/DrawableObject.cpp:30`
**Why:** It only causes extra state changes (see #50).
**Fix:** Remove it.

### #85 ⚪ `printf` with wrong types / mix of `printf` and `std::cout`
**Where:** `Application.cpp:303` + `:316` (`GLbyte` is signed, printed with `%02hhx`); everywhere a mix of `printf`, `std::cout` and `perror`
**Fix:** Use `GLubyte color[4]` and consistently use `std::cout` (or `std::format`/`std::print` in C++20/23).

### #86 ⚪ `abs`/`sqrt` without `std::`
**Where:** `Application.cpp:152-153`
**Why:** With only `<stdlib.h>`, `abs(float)` can resolve to the **int** overload, truncating `0.5f` to `0`.
**Fix:** `std::abs`, `std::sqrt` (or `glm::` versions).

### #87 ⚪ Magic constants
- `3.141592653f` three times in `Clock.cpp:35-37` → `glm::two_pi<float>()`.
- Hard-coded FOV `60.0f` in `Application.cpp:420` (the camera's `fov` member is private) → `camera->getFov()`.
- Near/far `0.1f, 100.0f` in `Camera.cpp:14` → camera members.
- `0.1f` mouse sensitivity, `±89` pitch limit, `cameraSpeed`, `10.0f/3.0f` flashlight intensities.

### #88 ⚪ `rand()` / `srand(time(NULL))`
**Where:** `Application.cpp:38`, `ObjectManager.cpp` (many), `Firefly.cpp:28-30`, `Reflector.cpp:23-24`
**Why:** Poor quality, modulo bias, global state, int→float conversions (`rand() % 360` assigned to `float`).
**Fix:** One `std::mt19937` (seeded from `std::random_device`) plus `std::uniform_real_distribution<float>`.

### #89 ⚪ `TextureManager::getCubemap` uses the first face path as key
**Where:** `Src/Managers/TextureManager.cpp:18`
**Why:** If the same image is ever loaded both as a 2D texture and as a cubemap face, the wrong type is returned.
**Fix:** A separate `cubemaps` map, or a key built from all 6 paths joined.

### #90 ⚪ `Texture` minor issues
**Where:** `Src/Texture.cpp`
- `stbi_set_flip_vertically_on_load` is global state toggled per constructor (`:7`, `:25`). Use `stbi_set_flip_vertically_on_load_thread`, or set it once.
- The cubemap does not check `faces.size() == 6` (`:28`).
- `initFromData` binds `GL_TEXTURE_2D` instead of `target` (`:63`). This is fine today but is a trap.
- Textures are uploaded as `GL_RGBA`, not `GL_SRGB8_ALPHA8`, so lighting is computed in gamma space. This is an improvement idea, not a must.
- Asset paths are relative (`"Assets/…"`), so the program only works when started from the project root.

### #91 ⚪ `Scale::modifyScale(offset=true)` adds instead of multiplies
**Where:** `Src/Helpers/Transforms/Scale.cpp:14-15`
**Why:** "Offsetting" a scale by `(2,2,2)` from `(1,1,1)` gives `(3,3,3)`. That is surprising; scaling usually composes multiplicatively.
**Fix:** `factors *= f;` (it is unused right now, see #122).

### #92 ⚪ `SplineCurve` privately inherits `Observer`
**Where:** `Src/Helpers/SplineCurve.h:26` (`class SplineCurve: public Curve, Observer` → `Observer` is **private**)
**Why:** It is inconsistent with `CubicBezierCurve` (public). Converting to `Observer*` outside member functions would not compile.
**Fix:** `public Observer`.

---

## 7. Comments that do not match the code

### #93 ⚪ "All vertex shaders (except skybox) read a per-instance matrix…"
**Where:** `Src/Managers/ShaderProgramManager.cpp:29-30`
**Why:** False: `clock.vert` has no `instanceMatrix`. Drawing the clock instanced would put every instance in the same place.
**Fix:** Add `instanceMatrix` to `clock.vert`, or correct the comment.

### #94 ⚪ "Every material works for both DrawableObject and InstancedDrawableObject"
**Where:** `Src/Managers/MaterialManager.cpp:65`
**Why:** False for `clock` (see #93) and `skybox`.

### #95 ⚪ "Untextured materials – for models with layout pos/color/normal"
**Where:** `Src/Managers/MaterialManager.cpp:67-80`
**Why:** `clock`, `tree1`, `tree2` and `bush` use shaders with layout **pos/normal/color** (and `tree`/`bush` models only have 2 attributes). `porsheWheel` *is textured* (`janttto.png` + `textured_phong`) but sits under this header.
**Fix:** Move `porsheWheel` under "Textured lit materials" and correct the layout description per material.

### #96 ⚪ Earth/Moon "orbit around Sun again to apply the orbit rotation after the tilt"
**Where:** `Src/CustomObjects/Earth.cpp:31-32`, `Moon.cpp:31-32`
**Why:** The second `orbit_rotation_transform` comes *after* the tilt, so it rotates around the **tilted local Y axis**. It does not re-apply the orbit; it adds the orbit angle to the planet's own spin (`spin = axis_rotation_angle + orbit_rotation_angle`). For the Moon, it adds the Earth's orbit angle to the Moon's orbital angle. The comment describes something different from what happens.
**Fix:** Either remove that transform (if the spin should be independent), or reword the comment to: "spin the planet around its tilted axis by the orbit angle as well, so the same side …".

### #97 ⚪ Error messages in `TransformComponent` blame the wrong thing
**Where:** `Src/Helpers/Transforms/TransformComponent.cpp:8`, `:11`, `:14`
**Why:** "Called modifyTranslate without index on composite type" is thrown for *any* type that does not override, e.g. `Rotate::modifyTranslate` or `NoTransform`.
**Fix:** "modifyTranslate(vec3) is not supported by this transform type." (It disappears with #29.)

### #98 ⚪ `Curve::getValue` messages
**Where:** `Src/Helpers/Curve.cpp:8`, `:11`, `SplineCurve.cpp:171`
**Why:** "must be larger than 0" while `0` is allowed; it should say "must be in [0, 1]".

### #99 ⚪ "Check specialization/compilation status"
**Where:** `Src/ShaderProgram.cpp:108`
**Why:** Shaders here are never specialized (that is a SPIR-V concept). It only checks compilation.

### #100 ⚪ "// close the loop" / "// 8 segments * 3 + 1 control points"
**Where:** `ObjectManager.cpp:497`, `SceneManager.cpp:177`
**Why:** The loop is closed only geometrically, not logically (see #12). The `25` duplicates `trackSegmentCount * 3 + 1` from another file.
**Fix:** Use `carCurve->getPointCount()` instead of the literal.

*(All other comments were checked and match the code: e.g. `Model.cpp:46-48`, `SplineCurve.h:11-19`,
`SplineCurve.cpp:38`, `:45`, `:48`, `:52`, `:101`, `:111`, `:127`, `Car.cpp:15`, `:34`, `MovingSuperman.cpp:49`,
`Sun.cpp:11`, `Firefly.cpp:41`, `Triangle.cpp:23`, shader layout comments in `pos_*.vert`.)*

---

## 8. TODO comments

All `TODO` comments in `Src/` (plus one in a shader and `TODO.txt`), each with how to implement it.

### #101 `Application.cpp:16` – "move all of these somewhere where it makes sense"
Create `class EditorTool` (in `Src/Editor/EditorTool.h`) with members `EditMode mode`, `int nextObjectId`,
`Selection selection {DrawableObject*, Material* original}`, `glm::vec3 pointA, pointB`,
`DrawableObject* draggedControlPoint`. Move `mouseButtonCallback`'s body into
`EditorTool::onClick(Scene&, int objectId, glm::vec3 worldPos)` and the drag code into
`EditorTool::onDrag(Camera&, glm::vec2 deltaPixels)`. `Application` owns one `EditorTool` and forwards to it.

### #102 `Application.cpp:305` – "change to id, why is it index?"
It is called "index" because it is read with `GL_STENCIL_INDEX` (the stencil value). Semantically it is the
object ID written by `glStencilFunc(GL_ALWAYS, object->getID(), 0xFF)`. Rename it to `GLuint objectId` and add a
comment: `// object id stored in the stencil buffer by Scene::draw`. Better still, read it into `GLubyte`,
since the stencil is 8-bit.

### #103 `Application.cpp:357` – "ids should be recycled"
Keep an ID allocator:
```cpp
class IdAllocator {
    std::vector<int> freeIds; int next = 1;
public:
    int acquire() { if (!freeIds.empty()) { int id = freeIds.back(); freeIds.pop_back(); return id; } return next++; }
    void release(int id) { freeIds.push_back(id); }
};
```
Call `release(obj->getID())` on Backspace (and actually delete the object from `ObjectManager` with a new
`removeObject(name)`), and `acquire()` on placement. Keep IDs ≤ 255 (stencil) or switch to an integer ID attachment (#8).

### #104 `Application.cpp:415` – "understand" (`right`/`up` from the view matrix)
The view matrix is `V = R⁻¹·T⁻¹`. Its upper 3×3 is the **transpose** of the camera's rotation, so the *rows*
of `V` are the camera's axes in world space: row 0 = right, row 1 = up, row 2 = −forward. glm is column-major
(`view[col][row]`), so `(view[0][0], view[1][0], view[2][0])` is row 0 (right) and `(view[0][1], view[1][1], view[2][1])` is row 1 (up).
`unitsPerPixel` is the height of the view frustum at the point's distance (`2·d·tan(fov/2)`) divided by the
window height in pixels. Replace the TODO with that comment, and take the FOV from the camera instead of `60.0f`.

### #105 `CurveModel.cpp:5` and `CurveModel.h:11` – "Look into this"
The class works, but has the problems listed in #42 and #53: it re-samples every frame, uses `GL_STATIC_DRAW`
for dynamic data, and validates after allocating. Implement: (1) `Model` constructor overload taking a `GLenum usage`;
(2) a `dirty` flag, set by making `SplineCurve` a `Subject` that notifies after `buildPointsMatrices()` while
`CurveModel` observes it; (3) re-sample only when dirty.

### #106 `CurveModel.cpp:6` – "move all these into body"
The `Model(...)` base constructor **must** stay in the initializer list (a base cannot be constructed in the
body). The members `curve, maxT, sampleCount, color` *can* move into the body, but the initializer list is
actually the better C++ style. The real problem is that `sampleCount * 6` is evaluated *before* the
`sampleCount < 2` check (a negative value → `std::length_error`). Solution: a static helper that validates first:
```cpp
static int validated(int n) { if (n < 2) throw std::invalid_argument("…"); return n; }
CurveModel(...) : Model(std::vector<float>(validated(sampleCount) * 6, 0.0f), {3, 3}), …
```
Then the members can stay in the initializer list. Recommendation: close the TODO this way rather than moving them.

### #107 `CurveModel.cpp:10` and `SplineCurve.cpp:9` – "all exceptions should print caller"
C++20 has `std::source_location`:
```cpp
// Src/Helpers/Error.h
#include <source_location>
#include <stdexcept>
#include <string>
[[noreturn]] inline void fail(const std::string& msg,
        std::source_location loc = std::source_location::current()) {
    throw std::invalid_argument(std::string(loc.file_name()) + ":" + std::to_string(loc.line())
        + " (" + loc.function_name() + "): " + msg);
}
```
Replace every `throw std::invalid_argument("…")` with `fail("…")`. This gives the *throwing* function.
For the true *caller* (e.g. who called `getObject` with a bad name), add the same defaulted
`std::source_location loc = std::source_location::current()` parameter to `getObject/getModel/…` and pass it to `fail`.

### #108 `CubicBezierCurve.h:16` – "is public or protected first? Sort methods in cpp file and here"
Common convention (Google/LLVM/Qt style): `public` → `protected` → `private`, with constructors first, then
methods, then data members. Order the `.cpp` definitions the same way as the header. (With #40 the class disappears anyway.)

### #109 `CubicBezierCurve.cpp:28` – "might be better to just have 4 parameters, maybe not, since it acts as SplineCurve now"
Remove `CubicBezierCurve` and use `SplineCurve(1, {p0, p1, p2, p3})` (see #40). If you keep it, prefer
`std::array<TransformComponent*, 4>` over 4 separate parameters: the size is then checked at compile time and
the runtime `size() != 4` check disappears.

### #110 `CubicBezierCurve.cpp:55` – "remove and add observer"
```cpp
void CubicBezierCurve::setByIndex(int index, TransformComponent* p) {
    if (index < 0 || index >= 4) fail("…");
    pointTransforms[index]->detach(this);
    pointTransforms[index] = p;
    p->attach(this);
    buildPointsMatrix();
}
```
(Careful: if the same transform is used twice in the curve, only detach when it no longer appears.)

### #111 `DrawableObject.h:16` – "I can just use the public attribute, no need for this method"
Do the opposite: keep `setMaterial` and make `material` **private** (add `getMaterial()`). A setter is the
place where you can later re-register the shader in the scene (#46) or update the camera (#31). Public
fields are what caused #10 and #36.

### #112 `DrawableObject.cpp:29` – "look into this"
The call is correct. It is a template method: `getInstanceVbo()`/`getInstanceCount()` are virtual, so
`InstancedDrawableObject` supplies its buffer and count, while a normal object uses a shared 1-matrix identity
VBO. Possible cleanup: move the instance buffer handling into a small `InstanceBuffer` class, which
`DrawableObject` owns (count 1) and `InstancedDrawableObject` fills with N matrices. Then `draw` is
`model->draw(instances)` and the two virtuals disappear. Also see #54.

### #113 `Scene.cpp:35` – "is this unused? remove!"
Yes, it is unused (`grep` finds no caller), and `Scene::cameras` is never read. Delete `Scene::addCamera` (`Scene.h:19`, `Scene.cpp:35-37`) and the `cameras` member (`Scene.h:38`).

### #114 `Scene.cpp:50` – "throw error"
```cpp
Camera* Scene::getActiveCamera() const {
    if (activeCamera == nullptr) throw std::runtime_error("Scene has no active camera");
    return activeCamera;
}
```
Callers inside GLFW callbacks must catch (#15).

### #115 `Car.cpp:28` – "Look into this"
`getDirection(t)` is the normalised derivative of the spline, i.e. the tangent. Yaw = `atan2(x, z)` (the
model faces +Z) and pitch = `atan2(y, |xz|)` are correct. Things to improve: (1) guard against a zero
derivative (#68); (2) instead of Euler angles, build the rotation directly:
`glm::mat4 rot = glm::inverse(glm::lookAt(vec3(0), direction, vec3(0,1,0)))` (or `glm::quatLookAt`),
which handles any direction without gimbal issues; (3) the car is placed at `getValue(t)` and *then* `t` is
advanced, so the speed uses the old `t`. That is fine at small `dt`. When `t` wraps, use
`t = std::fmod(t, segmentCount)` instead of `t = 0` so the leftover distance is kept.

### #116 `SceneManager.cpp:136` – "extract to variable"
```cpp
Light* flashlight = objectManager->getLight("flashlight");
forest->addLight(flashlight);
flashlight->getTransform()->attach(flashlight);
flashlight->attach(forest);
```
Do the same for `sun`, `sun2` (`:140-145`), the firefly lights (`:132-133`) and reflector lights (`:151-152`):
each currently looks up the same name 2-3 times.

### #117 Not in `Src/`, listed for completeness
- `Assets/shaders/skybox.vert:9` – "move outside shader for performance": `mat4(mat3(viewMatrix))` costs
  nothing at 36 vertices, so it is not worth moving. If you want it anyway: add a uniform
  `skyboxViewMatrix` set in `SkyBoxMaterial::use()` from `glm::mat4(glm::mat3(camera->getViewMatrix()))`.
  The material needs the camera for that (it gets it easily with the camera UBO from #31, where you can also
  store `viewNoTranslation`). Recommendation: delete the TODO.
- `TODO.txt` – *"na tabuli chybí horizontální čára u té velké"* (the large whiteboard is missing a horizontal
  line). This is a model/texture issue in `whiteboard.h` / `whiteboard.png`. Check whether the line exists in
  the texture (UV clipping or a mip-map issue at a grazing angle), or whether a triangle is missing in the model.
  `GL_LINEAR_MIPMAP_LINEAR` on a thin 1-px line often makes it disappear at a distance. Try anisotropic
  filtering (`GL_TEXTURE_MAX_ANISOTROPY`) or a thicker line in the texture.

---

## 9. Unused code

### #118 Duplicate model registration
`ModelManager.cpp:77` and `:98` both `addModel("sphere", …)`. The second replaces the first and leaks its
VAO/VBO. Remove line 98.

### #119 Unused files
| File | Why |
|---|---|
| `Src/CustomObjects/Superman.cpp`, `Superman.h` | entirely commented out (and reference classes that no longer exist: `Rotation`, `Translation`, `ShaderProgram`-based ctor) |
| `Assets/models/gift.h`, `Assets/models/rocket.h` | never included (105k + 66k lines) |
| `Assets/models/login.h` | included and loaded as model `"login"` but never used |
| `Assets/shaders/ambient.vert/.frag`, `blinnphong.vert/.frag`, `diffuse.vert/.frag`, `gray.frag`, `textured.vert/.frag` | not referenced by any `ShaderProgram` |
| `Assets/textures/wooden_floor.jpg` | only used by the unused `"textured"` material |

### #120 Unused models / materials (loaded at startup, never used by any object)
- Models: `"login"` (`ModelManager.cpp:87`), `"textured_plane"` (`:91`, identical data to `"ground"`).
- Material: `"textured"` (`MaterialManager.cpp:86`), which loads `wooden_floor.jpg` for nothing.

### #121 Commented-out code blocks
- `MaterialManager.cpp:26-57` (references the non-existent `TexturedMaterial`)
- `ShaderProgramManager.cpp:21-28` (references shader files that no longer exist: `basic.vert`, `phong.vert`, …)
- `Application.cpp:101` (`//glClearColor`), `:320` (`//movedControlPoint->visible = false;`)

Delete them; git keeps the history.

### #122 Unused methods
| Method | Location |
|---|---|
| `Application::addKeyCallback` | `Application.h:18`, `.cpp:90-92` (also conflicts with `setupCallbacks`) |
| `Application::getWindow` | `Application.h:19`, `.cpp:94-96` |
| `Scene::addCamera` | `Scene.h:19`, `.cpp:35-37` (see TODO #113) |
| `Scene::startGameObjects` | `Scene.h:30`, `.cpp:91-95`, never called, so `SceneObject::start()` **never runs** (either call it in `setActiveScene` the first time, or remove `start()`) |
| `SceneObject::start` | `SceneObject.h:17`, `.cpp:13`, see above |
| `SplineCurve::setContinuity`, `getContinuity` | `SplineCurve.h:57-58`, `:65-67`, `.cpp:156-159` (could be bound to a key in the car scene, e.g. C to cycle C0/G1/C1) |
| `CubicBezierCurve::setByIndex` | `.h:26`, `.cpp:51-57` |
| `CubicBezierCurve::getDirection` | `.h:29`, `.cpp:18-20` (`Firefly` never uses it) |
| `Texture::getID` | `Texture.h:19` |
| `Material::setTexture` | `Material.h:19`, `.cpp:44-46` |
| `Scale::modifyScale`, `TransformComposite::modifyScale` | `Scale.cpp:13-20`, `TransformComposite.cpp:48-59` (nothing scales at runtime) |
| `Light(LightType)`, `Light(LightType, glm::vec3)` | `Light.cpp:10-21` |

### #123 Unused member variables
| Variable | Location |
|---|---|
| `Earth::sun` | `Earth.h:18`, set in `Earth.cpp:9`, never read |
| `Moon::sun` | `Moon.h:17`, set in `Moon.cpp:9`, never read |
| `Moon::axis_rotation_angle` | `Moon.h:19` |
| `MovingSuperman::position` | `MovingSuperman.h:20` |
| `Scene::cameras` | `Scene.h:38` |
| `Model::modelIndex` (+ the meaningless `vao = vbo = modelIndex` at `Model.cpp:6-8`, immediately overwritten by `glGen*`) | `Model.h:14`, `Model.cpp:60` |
| `Model::stride` (only used inside the constructor, could be local) | `Model.h:19` |
| `ShaderProgram::vertexShader`, `fragmentShader` (only used inside the constructor) | `ShaderProgram.h:24-25` |
| `Clock::secondsMatrix/minutesMatrix/hoursMatrix`, `hours/minutes/seconds` (only used inside `update`, could be locals) | `Clock.h:15-21` |
| `Texture`'s `channels` locals (filled by stb, never read) | `Texture.cpp:6`, `:27` |
| `CurveModel::vertexData` duplicates what is in the VBO (acceptable as a staging buffer, but could be a local) | `CurveModel.h:20` |

### #124 Unused global / dead value
- `mode = "PLACE"` (`Application.cpp:14`) is never set by any key and has no dedicated branch (and causes #1).

### #125 Unused / redundant includes
- `Reflector.h:7` includes `Translate.h` (not used in the header).
- `Clock.cpp:4-5` include `<ctime>`/`<cstdio>`, already pulled in by `includer.h` (fine to keep if #71 is done).
- `Application.cpp:4` includes `Translate.h`, which is used, but only for the inline `new Translate`.

### #126 Unused parameters
- `window`, `scancode`, `mods` in the GLFW callbacks are mostly unused (normal for callbacks; mark them `[[maybe_unused]]` to silence warnings).
- `index` in `Reflector` is used only for the X position.

### #127 Empty `private:` section
`NoTransform.h:12`.

---

## 10. Build system

### #128 ⚪ CMake globs a folder that does not exist
**Where:** `CMakeLists.txt:21-22`, `:42` (`Src/Lights`)
**Fix:** Remove those lines, or move `Light.*` into `Src/Lights/` as was apparently planned.

### #129 ⚪ Two build systems that must be kept in sync by hand
**Where:** `CMakeLists.txt` and `Grafika.vcxproj` + `.filters` + `.slnx`
**Why:** Any added or renamed file must be added to both. The vcxproj still lists `Superman.*` and the typo `TriangleSwtiched.cpp`.
**Fix:** Use only CMake (Visual Studio opens CMake projects natively), or generate the `.vcxproj` from it.

### #130 ⚪ `file(GLOB …)` for sources
**Why:** Works with `CONFIGURE_DEPENDS`, but CMake docs discourage it, and it also compiles the commented-out files.
**Fix:** Optional: list the sources explicitly.

### #131 ⚪ No compiler warnings enabled
**Fix:** `target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Wshadow)` (or `/W4` on MSVC).
This would have caught #14 (`-Wshadow`), the signed/unsigned comparisons (#13, `SplineCurve.cpp:8`, `:11`, `:144`), and the unused members (#123).

### #132 ⚪ Comments in `CMakeLists.txt` start at "# 3." and "# 4."
Leftover numbering from a template; steps 1 and 2 are missing. Cosmetic.

---

## 11. Suggested fix order

1. **Crashes and clear bugs, each a few lines:** #1, #2, #3, #4, #5, #6, #7, #11, #13, #15, #118
2. **Cheap robustness:** #10, #14, #18, #20, #61, #62, #68, #69, #70
3. **Dead code removal:** #119 – #127, #121, #113
4. **Performance basics:** #50 (uniform location cache), #51, #49 + #30 (composite cache + propagation)
5. **Bigger refactors (in this order):** #31 (camera UBO) → #34/#36 (light wiring) → #28/#29 (transform ownership and API) →
   #32/#33 (per-scene builders) → #23/#24/#25 (split `Application`, `update(dt)`)
