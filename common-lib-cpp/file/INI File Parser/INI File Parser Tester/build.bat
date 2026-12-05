:: Build script for test
@ECHO OFF

:: with delayed expansion enabled, we can use !varName! syntax to expand
:: variables at execution time, rather than at parse time
:: this is useful when working with loops where the value of a variable can change
SetLocal EnableDelayedExpansion

:: initialize the cppFileNames variable as an empty string
SET cppFileNames=

:: Get a list of all .cpp files
:: Syntax description:
:: '/R' specifies that the loop should work recursively, starting from the current directory
:: '%%f' is the for loop variable that holds the file name of each '.cpp' file found during the iteration
:: 'IN (*.cpp)' tells the loop to look at all files with the '.cpp' extension
:: 'DO (...)' specifies the commands to be executed for each file found
:: SET cppFileNames=!cppFileNames! "%%f" appends the current '.cpp' file name to the cppFileNames variable, with
:: each file name enclosed in double quotes
:: e.g "src\file1.cpp" "src\subdir\file2.cpp" "src\subdir\file3.cpp"
FOR /R %%f IN (*.cpp) DO (
    SET cppFileNames=!cppFileNames! "%%f"
)

SET assembly=INI File Parser Tester

:: '-g' instructs clang++ to generate debugging information. This includes metadata that allows a debugger
:: to provide useful information about the source code such as var names, line numbers, function names
:: '-Wall': enable most of the common compiler warnings, '-Werror': treats all warnings as errors. If a warning is
:: triggered, the compilation will fail
SET compilerFlags=-g -Wall -Werror -std=c++20

:: '-Isrc': adds the "src" directory to the include path for header files, allowing the compiler to find
:: headers included in the C++ source files. Include path is relative to the current working directory which is the path
:: where batch file is located. Include path will be resolved as "../INI File Parser Tester/src"
SET includeFlags=-Isrc -I"../Parser/src"

SET linkerFlags=-L"../bin/" -l"INI File Parser"
:: this option defines the preprocessor macro '_DEBUG' for conditional compilation. It is equivalent to #define _DEBUG in
:: the source files. Multiple macros can be defined using multiple '-D' options
SET defines=-D_DEBUG

ECHO "Compiling %assembly%..."
:: invoke compiler and compile the source files into object files. '-c' tells the clang++ to compile the source files into
:: object files, but not to link them
clang++ -c %compilerFlags% %cppFileNames% %includeFlags% %defines%

:: initialize the objFiles variable as an empty string
SET objFiles=

:: Collect object files
:: Syntax description:
:: iterates over the filenames stored in the cppFileNames variable
:: "%%~nf.o" -> '%%~nf': get file name without extension from '%%f'. For example if '%%f' is "src\file1.cpp", '%%~nf' will be file1
::              '.o' is appended to the base file name to form the object file name. For instance "file.o"
FOR %%f IN (%cppFileNames%) DO (
    SET objFiles=!objFiles! "%%~nf.o"
)

ECHO "Linking %assembly%..."

:: link the object files into an executable
:: command description: -g          -> this flag tells the compiler to keep or to include debugging information in the output file
::                      %objFiles%  -> specifies the object files stored in variable %objFiles%
::                      -o          -> flag used to specify the output file name e.g "../bin/INI File Parser Tester.exe"
clang++ -g %objFiles% %linkerFlags% -o "../bin/%assembly%.exe"

:: Cleanup the object files
:: command description: DEL -> command used in Windows to delete one or more files
::                      /Q  -> stands for "Quiet mode" which tells the 'DEL' command to not prompt for confirmation before deleting the files
::                      *.o -> wildcard that matches all files with the '.o' extension
DEL /Q *.o
ECHO "%assembly% build sucessfully" 