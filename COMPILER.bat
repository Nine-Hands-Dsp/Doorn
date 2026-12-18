@echo off
rem Doorn (NINE HANDS | DSP) : compilation locale du VST3 sous Windows
rem Pre-requis : Visual Studio 2022 (charge de travail "Developpement Desktop en C++"), CMake et Git.
rem JUCE 8.0.15 est telecharge automatiquement au premier lancement (connexion internet requise).
cd /d "%~dp0"
cmake -B build -G "Visual Studio 17 2022" -A x64 || goto err
cmake --build build --config Release --parallel || goto err
echo.
echo Done : build\Doorn_artefacts\Release\VST3\Doorn.vst3
echo Copiez ce dossier dans C:\Program Files\Common Files\VST3
pause
exit /b 0
:err
echo ECHEC de la compilation
pause
exit /b 1
