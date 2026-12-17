$ErrorActionPreference = "Stop"

Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem

$PluginRoot = $PSScriptRoot
$CLionHome = "D:\CLion 2026.3.0.3"
$Javac = Join-Path $CLionHome "jbr\bin\javac.exe"
$CLionLibGlob = Join-Path $CLionHome "lib\*"

$SrcFile = Join-Path $PluginRoot "src\local\algoarchive\ArchiveMainAction.java"
$ResourceXml = Join-Path $PluginRoot "resources\META-INF\plugin.xml"

$BuildDir = Join-Path $PluginRoot "build"
$ClassesDir = Join-Path $BuildDir "classes"
$DistDir = Join-Path $PluginRoot "dist"
$JarPath = Join-Path $BuildDir "algo-archive.jar"
$ZipPath = Join-Path $DistDir "algo-archive.zip"

$InstallPluginDir = "C:\Users\admin\AppData\Roaming\JetBrains\CLion2026.3\plugins\algo-archive"
$InstallLibDir = Join-Path $InstallPluginDir "lib"
$InstallJarPath = Join-Path $InstallLibDir "algo-archive.jar"

if (Test-Path $BuildDir) {
    Remove-Item $BuildDir -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $ClassesDir | Out-Null
New-Item -ItemType Directory -Force -Path $DistDir | Out-Null

Write-Host "[1/4] Compiling ArchiveMainAction.java..."
& $Javac -encoding UTF-8 -cp $CLionLibGlob -d $ClassesDir $SrcFile
if ($LASTEXITCODE -ne 0) {
    throw "javac failed with exit code $LASTEXITCODE"
}

Write-Host "[2/4] Copying META-INF/plugin.xml..."
$TargetMetaInf = Join-Path $ClassesDir "META-INF"
New-Item -ItemType Directory -Force -Path $TargetMetaInf | Out-Null
Copy-Item $ResourceXml (Join-Path $TargetMetaInf "plugin.xml") -Force

Write-Host "[3/4] Packaging algo-archive.jar..."
$JarStream = [System.IO.File]::Open($JarPath, [System.IO.FileMode]::Create)
try {
    $JarArchive = New-Object System.IO.Compression.ZipArchive($JarStream, [System.IO.Compression.ZipArchiveMode]::Create, $false)
    try {
        $Files = Get-ChildItem -Path $ClassesDir -Recurse -File
        foreach ($File in $Files) {
            $RelPath = $File.FullName.Substring($ClassesDir.Length + 1).Replace('\', '/')
            [System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile($JarArchive, $File.FullName, $RelPath, [System.IO.Compression.CompressionLevel]::Optimal) | Out-Null
        }
    } finally {
        $JarArchive.Dispose()
    }
} finally {
    $JarStream.Dispose()
}

Write-Host "[4/4] Installing to CLion plugins directory and creating dist zip..."
New-Item -ItemType Directory -Force -Path $InstallLibDir | Out-Null
Copy-Item $JarPath $InstallJarPath -Force

if (Test-Path $ZipPath) {
    Remove-Item $ZipPath -Force
}
$ZipStream = [System.IO.File]::Open($ZipPath, [System.IO.FileMode]::Create)
try {
    $ZipArchive = New-Object System.IO.Compression.ZipArchive($ZipStream, [System.IO.Compression.ZipArchiveMode]::Create, $false)
    try {
        [System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile($ZipArchive, $JarPath, "algo-archive/lib/algo-archive.jar", [System.IO.Compression.CompressionLevel]::Optimal) | Out-Null
    } finally {
        $ZipArchive.Dispose()
    }
} finally {
    $ZipStream.Dispose()
}

Write-Host "[Done] Installed: $InstallJarPath"
Write-Host "[Done] Dist zip:  $ZipPath"
