@echo off
setlocal EnableExtensions
rem Run: prepare_music.bat "C:\path\to\approved-mp3s"
rem Name approved files track01.mp3 through track10.mp3 first.
if "%~1"=="" goto usage
where ffmpeg >nul 2>nul
if errorlevel 1 (echo FFmpeg not found in PATH. & exit /b 1)
if not exist "%~dp0..\music" mkdir "%~dp0..\music"
for %%N in (01 02 03 04 05 06 07 08 09 10) do (
  if exist "%~1\track%%N.mp3" (
    ffmpeg -nostdin -v error -y -i "%~1\track%%N.mp3" -map 0:a:0 -ac 1 -ar 22050 -c:a pcm_s16le "%~dp0..\music\track%%N.wav"
    if errorlevel 1 (echo Conversion failed for track%%N & exit /b 1)
  ) else echo Missing track%%N.mp3 - procedural fallback will be used.
)
echo Copy the music folder next to default.xex or default.exe.
exit /b 0
:usage
echo Usage: prepare_music.bat "C:\folder\with\track01.mp3 ... track10.mp3"
exit /b 1
