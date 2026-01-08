cd html
@echo off
setlocal enabledelayedexpansion
>..\filelist.txt (
    for /f "delims=" %%i in ('powershell -Command "Get-ChildItem -Recurse -File -Name"') do (
        set "filePath=%%i"
        set "filePath=!filePath:\=/!"
        echo !filePath!
    )
)
REM -c 1: 啟用 Heatshrink 壓縮以節省 Flash 空間
..\mkespfsimage -c 1 < ..\filelist.txt > ..\webpages.neonrtfs
del ..\filelist.txt && cd ..
