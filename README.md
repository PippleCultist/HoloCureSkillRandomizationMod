# HoloCure Skill Randomization Mod

A HoloCure mod that randomizes the main weapons, skills, and specials of every hololive member.

## AI Disclosure
I have not used AI to write any code or contribute to this project. I cannot confirm if the dependencies that this project uses have any AI usage or not. If you wish to contribute to this project, please refrain from using AI.

## Installation Steps
# Follow these instructions if you've used mods before December 2025
- Run `AurieManager.exe` and uninstall Aurie from `HoloCure.exe`
    - The latest version of Aurie is moving away from AurieManager and is instead patching the game to run the mods. This has the benefit of not requiring admin privileges anymore and easily disabling mods by deleting the mods folder or replacing the original exe without crashing.
# Normal installation steps
- Download `HoloCureSkillRandomizationMod.dll` and `CallbackManagerMod.dll` from the latest version of the mod https://github.com/PippleCultist/HoloCureSkillRandomizationMod/releases
- Download `AurieInstaller.exe` from the latest version of Aurie (If it's not in the latest release, use the newest one that has it) https://github.com/AurieFramework/Aurie/releases
- Launch `AurieInstaller.exe`, click `Find my game!`, and select `HoloCure.exe`
    - You can find `HoloCure.exe` through Steam by clicking `Browse local files`
- Click `Confirm Version`
- Go to the `mods` folder where `HoloCure.exe` is located and locate the `Aurie` folder.
    - In the `Aurie` folder, copy over `HoloCureSkillRandomizationMod.dll` and `CallbackManagerMod.dll`
    - If you are playing on Linux, download `AurieCore.dll` from https://github.com/PippleCultist/Aurie/releases/tag/TestBuild3 and replace it in the `Native` folder
- Running the game either using the executable or through Steam should now launch the mods as well
## Common Issues
- If you deleted the mods folder and are seeing `Missing game executable`, you most likely didn't click `Uninstall Aurie` in AurieManager before deleting the folder. To fix this issue, uninstall Aurie through AurieManager.
## Before Playing
Make sure to make a backup of `AppData\Local\HoloCure\save_n.dat`, `AppData\Local\HoloCure\save.dat`, `AppData\Local\HoloCure\backup_save_n.dat`, and `AppData\Local\HoloCure\backup_save.dat` if they exist.

## Setting the skills manually

If you want to manually set which hololive member has a certain skill, then go to `ModData/SkillRandomizationMod/SkillMapping.json` and modify the names. Be aware that certain combinations may cause the game to crash.

## Rerandomizing the skills

If you wish to get a new randomization, just delete `ModData/SkillRandomizationMod/SkillMapping.json`