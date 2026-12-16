# After Hours at GUC

Explore the exam hall and evaluation room at the German University in Cairo. Pull out the empty chair, inspect the exam booklet, or switch on horror mode to see what changes across campus.

**NormalizedGentlemen** · DMET 502 Computer Graphics · Winter 2026

## Play on Windows

Use 64-bit Windows 10 or 11 with a graphics driver that supports OpenGL 4.3. Double-click **Play.cmd** in the cloned folder. It unpacks the Windows game into `build\Play` and starts it full screen. Press **Esc** to quit.

```powershell
git clone https://github.com/profadham/elsare3_elawy.git
cd elsare3_elawy
.\Play.cmd
```

You can also [download the Windows game](AfterHours-Windows.zip), extract the entire archive, and run **AfterHours.exe** from the extracted folder. The package includes the models, textures, shaders, sounds and runtime DLLs. Keep them together.

[Watch the narrated demo](demo/After%20Hours%20at%20GUC.mp4) · 2 min 51 sec

## Controls

| Key | Action |
| --- | --- |
| W / A / S / D | Walk forward, left, backward or right |
| Arrow keys or left mouse drag | Look around |
| E | Interact with a nearby object while facing it |
| 1 / 2 | Enter the exam hall or evaluation room |
| F1 / F2 / F3 | View the room from above, the front or the side |
| F4 or V | Return to perspective, then press again to switch first and third person |
| Mouse wheel | Zoom in perspective |
| J / K / L | Cycle moonlight, point light or flashlight intensity |
| H | Toggle horror mode |
| Esc | Quit |

## Build from source

Open **AfterHours.sln** in Visual Studio 2022 with **Desktop development with C++**, the v143 toolset and a Windows 10 or 11 SDK. Select **x64** and **Debug** or **Release**, then press **F5**.

From a Developer PowerShell for Visual Studio, you can also run

```powershell
msbuild AfterHours.sln /m /p:Configuration=Release /p:Platform=x64
cd build\Release
.\AfterHours.exe
```

The build uses the headers and libraries in `dependencies`. It extracts the runtime assets and Assimp DLL from the Windows package and copies the three editable shaders into the output folder. Visual Studio starts the game in that folder so relative paths resolve correctly. Use F5 to run your changes. `Play.cmd` always launches the packaged version.

## Credits

Adham Jalaal, Mohemed Enan, Youssed Maged and Omar Abdelwahab.

The game package includes model credits in `models/campus/CREDITS.txt`, individual asset licenses beside the models, and the sources and license for Kenney’s Impact Sounds in `audio`. The seated student from Fanix Studio is distributed as part of the packaged game. Its license restricts separate redistribution. Library notices are in [dependencies/licenses](dependencies/licenses).
