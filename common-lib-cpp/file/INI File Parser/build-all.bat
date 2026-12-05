@ECHO OFF
CLS
REM Build Everything

ECHO "Build everything..."

PUSHD Parser
CALL build.bat
POPD
IF %ERRORLEVEL% NEQ 0 (echo Error:%ERRORLEVEL% && exit)

:: Changes the current directory to the INI File Parser Tester directory and pushes the old directory onto a stack
PUSHD INI File Parser Tester
:: call and execute the build.bat file from the folder
CALL build.bat
:: Restores the previous directory saved by PUSHD and changes the current directory to that saved directory
POPD

IF %ERRORLEVEL% NEQ 0 (echo Error:%ERRORLEVEL% && exit)
:: %ERRORLEVEL% is an environment variable that contains the exit code of the last executed command or script.
:: It is used to determine whether the previous command or script completed successfully or encountered an erro
:: NEQ 0: This means "Not Equal to 0." In the context of batch scripting, an exit code of 0 typically indicates success,
:: while any non-zero exit code indicates an error
:: echo Error:%ERRORLEVEL%: This command prints an error message along with the value of %ERRORLEVEL%. This helps in diagnosing
:: what went wrong by showing the exit code of the failed command.
:: &&: This is a conditional operator that allows you to execute the next command only if the preceding command succeeds. In this case,
:: it's used to ensure that exit is only executed if the echo command succeeds

ECHO "All assemblies built successfully."