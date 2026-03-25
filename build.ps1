gcc -Wall -Wextra -O2 src/main.c src/utils.c src/index.c src/search.c -o search_engine.exe
if ($?) {
    Write-Host "Build successful! Run .\search_engine.exe to start." -ForegroundColor Green
} else {
    Write-Host "Build failed." -ForegroundColor Red
}
