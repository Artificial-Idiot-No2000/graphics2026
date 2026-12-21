$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force build | Out-Null
function Get-LabDependency($name, $url, $sha) {
    $archive = "build/$name.zip"
    if (!(Test-Path $archive)) {
        curl.exe --fail --location --retry 2 $url -o $archive
        if ($LASTEXITCODE) { throw "Download failed: $name" }
    }
    if ((Get-FileHash $archive -Algorithm SHA256).Hash -ne $sha) {
        throw "Invalid archive: $archive"
    }
    tar.exe -xf $archive -C build
    if ($LASTEXITCODE) { throw "Unpack failed: $name" }
}
Get-LabDependency glfw 'https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.bin.WIN64.zip' '54EFA829400F2A0537F742B2B3BDD74E437BB4F2F048E4B7D3C5557D11A611E6'
Get-LabDependency glm 'https://github.com/g-truc/glm/releases/download/1.0.1/glm-1.0.1-light.zip' '9A995DE4DA09723BD33EF194E6B79818950E5A8F2E154792F02E4615277CFB8D'
$glfw='build/glfw-3.4.bin.WIN64'
gcc -O2 -Ivendor -c vendor/glad.c -o build/glad.o
if ($LASTEXITCODE) {throw 'GLAD compilation failed'}
foreach ($src in 'Lab1/Square.cpp','Lab1/Rotor.cpp','Lab2/Orbit.cpp') {
    $app=[IO.Path]::GetFileNameWithoutExtension($src)
    g++ -std=c++17 -O2 -I. -Ivendor -Ibuild "-I$glfw/include" $src build/glad.o "$glfw/lib-mingw-w64/libglfw3.a" -lgdi32 -lopengl32 -static -mwindows -o "$app.exe"
    if ($LASTEXITCODE) {throw "$app compilation failed"}
    Write-Host "$app.exe OK"
}
