# Simple 2D Kinematic Chain

![app](./resources/app_screenshot.png)

## About project 

This is the third project created during *"Programming Numerically Controlled Devices"* course, specialty **CAD/CAM systems design** of degree in *Computer Science and Information Systems* at *Warsaw University of Technology*. 

The project's purpose is to show how for a simple 2D kinematic chain, consisting of 2 links and surrounded by rectangle obstacles, find a path in the parameter space. The chain is parametrised with 2 angles $`\alpha_1`$ and $`\alpha_2`$. The lengths of the links are $`L_1`$ and $`L_2`$ respectively. To implement the project the **inverse kinematic** problem had to be solved and implemented. 

<img src="./resources/ChainDefinition.jpg" width="500em">

## Navigation

There are 3 different modes in the project:
- <img src="./resources/chain.png" width="12em"> *Chains Definition* - allows to define start and end chains;
- <img src="./resources/rectangle.png" width="12em"> *Obstacles Definition* - allows to add or remove rectangle obstacles;
- <img src="./resources/animation.png" width="12em"> *Animation* - available only if start and end chains are defined. Finds the path in the parameter space and animates it;

Navigation depends on currently selected mode. 

<table>
    <tbody>
		<tr>
            <th colspan=2> Chain Definition </th>
        </tr>
		<tr>
            <td><kbd>LMB</kbd></td>
            <td>switches prefered solution if two solutions are found</td>
        </tr>
		<tr>
            <td><kbd>RMB</kbd></td>
            <td>accepts solution if it exists</td>
        </tr>
		<tr>
            <td><kbd>MMB</kbd></td>
            <td>switches current chain to define If both start and end chains are defined</td>
        </tr>
		<tr>
            <th colspan=2> Obstacles Definition </th>
        </tr>
		<tr>
            <td><kbd>LMB</kbd></td>
            <td>first click start creation of a new obstacle. Second click accepts the obstacle</td>
        </tr>
		<tr>
            <td><kbd>RMB</kbd></td>
            <td>deletes obstacle if mouse cursor is over it</td>
        </tr>
	</tbody>
</table>

## Compilation

### MS Windows 

All subsequent commands should be called from Windows Power Shell.

```
> git clone --recurse-submodules -j8 https://github.com/Tolisz/PUSN_PR2.git
> cd PUSN_PR2
> cmake -S . -B build
> cmake --build build --config Release
```

```
.\build\Release\PUSN_RP2.exe
```

### Linux 

All subsequent commands should be called from terminal. Compilation was checked using **g++** (version 11.4.0) and **clang++** (version 14.0.0) compilers.

```
$ git clone --recurse-submodules -j8 https://github.com/Tolisz/PUSN_PR2.git
$ cd PUSN_PR2
$ cmake -S . -B build
$ cmake --build build --config Release -j 26
```

```
./build/PUSN_RP2
```

## Used Libraries

Libraries `GLFW`, `GLM`, `STB` and `ImGui` are used as submodules located in `externals` directory. `GLAD` is used as a generated file from [glad](https://glad.dav1d.de/) web page. 

| Library | Licence |
| :---:   | :---:   |
| [GLFW](https://github.com/glfw/glfw) | [Zlib](https://github.com/glfw/glfw?tab=Zlib-1-ov-file#readme) |
| [GLM](https://github.com/g-truc/glm) | [Modified MIT](https://github.com/g-truc/glm?tab=License-1-ov-file#readme)|
| [ImGui](https://github.com/ocornut/imgui) | [MIT](https://github.com/ocornut/imgui?tab=MIT-1-ov-file#readme)| 
| [GLAD](https://github.com/Dav1dde/glad) | [MIT](https://github.com/Dav1dde/glad?tab=License-1-ov-file#readme) | 
| [STB](https://github.com/nothings/stb) | [Modified MIT](https://github.com/nothings/stb?tab=License-1-ov-file#readme) | 