#Requires -Version 5.1

# ==============================================================================
# Generate Registry Files
# ==============================================================================

# ------------------------------------------------------------------------------
# 1. プロジェクトルートフォルダ（Assetsが存在する階層）の自動検出
# ------------------------------------------------------------------------------

$currentDir = if ($PSScriptRoot) { $PSScriptRoot } else { (Get-Location).Path }
$projectFolder = $currentDir

while ($projectFolder -and -not (Test-Path -LiteralPath (Join-Path $projectFolder "Assets"))) {
    $parent = Split-Path -Path $projectFolder -Parent

    if ($parent -eq $projectFolder) {
        break
    }

    $projectFolder = $parent
}

if (-not (Test-Path -LiteralPath (Join-Path $projectFolder "Assets"))) {
    $projectFolder = $currentDir
}

# ------------------------------------------------------------------------------
# パス定義
# ------------------------------------------------------------------------------

$RegistryFolder     = Join-Path $projectFolder "Assets\Registry"
$ShaderFolder       = Join-Path $projectFolder "Assets\Shader"
$ModelFolder        = Join-Path $projectFolder "Assets\Model"
$JsonFolder         = Join-Path $projectFolder "Assets\JsonFiles"
$ShaderSettingsPath = Join-Path $projectFolder "Assets\JsonFiles\AssetsJsonFile\ShaderSettings.json"

# ------------------------------------------------------------------------------
# Registry フォルダ作成
# ------------------------------------------------------------------------------

if (-not (Test-Path -LiteralPath $RegistryFolder)) {
    New-Item -ItemType Directory -Path $RegistryFolder -Force | Out-Null
}

# ==============================================================================
# Shader Registry
# ==============================================================================

$OutputFilePS = Join-Path $RegistryFolder "PSFiles.txt"
$OutputFileMS = Join-Path $RegistryFolder "MSFiles.txt"
$OutputFileCS = Join-Path $RegistryFolder "CSFiles.txt"

$linesPS = @()
$linesMS = @()
$linesCS = @()

$registeredShaderKeys = New-Object System.Collections.ArrayList

if (Test-Path -LiteralPath $ShaderFolder) {
    $baseUri = New-Object System.Uri ($projectFolder + [System.IO.Path]::DirectorySeparatorChar)
    $files = Get-ChildItem -Path $ShaderFolder -Recurse -File

    foreach ($file in $files) {
        # hlsli除外
        if ($file.Extension.ToLowerInvariant() -eq ".hlsli") {
            continue
        }

        # Assets/Shader 直下の第一階層フォルダ（PS, MS, CS）を取得
        $relativePathFromShader = $file.FullName.Substring($ShaderFolder.Length + 1)
        $topCategory = ($relativePathFromShader -split '[\\/]')[0]

        $key = $file.BaseName + $topCategory

        if (-not $registeredShaderKeys.Contains($key)) {
            $null = $registeredShaderKeys.Add($key)
        }

        $fileDirUri = New-Object System.Uri ($file.DirectoryName + [System.IO.Path]::DirectorySeparatorChar)
        $relativeUri = $baseUri.MakeRelativeUri($fileDirUri)
        $value = [System.Uri]::UnescapeDataString($relativeUri.ToString())

        if ($value -eq "./" -or $value -eq ".") {
            $value = ""
        }
        elseif (-not $value.EndsWith("/")) {
            $value += "/"
        }

        $line = "key: `"$key`" , value: `"$value`""

        # 第一階層のカテゴリ名（PS / MS / CS）で振り分け
        if ($topCategory -eq "PS") {
            $linesPS += $line
        }