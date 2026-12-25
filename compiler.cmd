@echo off
setlocal
set "VS=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools"
if not exist "%~dp0Lab\Main01.uproject" exit /b 2
if not exist "%~dp0Lab\Compiler" mkdir "%~dp0Lab\Compiler"
pushd "%~dp0Lab\Compiler" || exit /b 3
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 4
echo #include ^<iostream^> > check.cpp
echo int main(){std::cout ^<^< "MSVC " ^<^< _MSC_FULL_VER ^<^< " x64 bytes " ^<^< sizeof(void*) ^<^< std::endl;return sizeof(void*)==8?0:1;} >> check.cpp
cl /EHsc /std:c++20 /W4 /WX check.cpp /Fe:check.exe || exit /b 5
check.exe
set "RC=%ERRORLEVEL%"
popd
exit /b %RC%
