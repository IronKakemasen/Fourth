param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$sceneName
)

$ErrorActionPreference = "Stop"

# シーン名を整形
$sceneName = $sceneName.Trim().Trim('"').Trim("'")

if ($sceneName.EndsWith(".json", [System.StringComparison]::OrdinalIgnoreCase)) {
    $sceneName = $sceneName.Substring(0, $sceneName.Length - 5)
}

# シーン名の妥当性チェック
if ([string]::IsNullOrWhiteSpace($sceneName) -or
    $sceneName.IndexOfAny([System.IO.Path]::GetInvalidFileNameChars()) -ge 0 -or
    $sceneName.Contains("/") -or
    $sceneName.Contains("\") -or
    $sceneName -eq "." -or
    $sceneName -eq "..") {

    Write-Host "エラー: 無効なシーン名です。" -ForegroundColor Red
    exit 1
}

# プロジェクトルートを自動検出
$currentDir = Get-Item -LiteralPath $PSScriptRoot
$projectRoot = $null

while ($null -ne $currentDir) {
    $assetsPath = Join-Path $currentDir.FullName "Assets"

    if (Test-Path -LiteralPath $assetsPath -PathType Container) {
        $projectRoot = $currentDir.FullName
        break
    }

    $currentDir = $currentDir.Parent
}

if ($null -eq $projectRoot) {
    Write-Host "エラー: Assets フォルダが見つかりません。" -ForegroundColor Red
    exit 1
}

# SceneData ディレクトリ
$baseDir = Join-Path $projectRoot "Assets\JsonFiles\SceneData"

# シーン名のフォルダ
$sceneDir = Join-Path $baseDir $sceneName

# 既存フォルダの上書き防止
if (Test-Path -LiteralPath $sceneDir) {
    Write-Host "エラー: 既に存在します: $sceneDir" -ForegroundColor Red
    exit 1
}

# シーンフォルダを作成
New-Item -ItemType Directory -Path $sceneDir -Force | Out-Null

# SceneConfig.json
$sceneConfig = @'
{
    "alwaysUpdateStatic": false
}
'@

# GameObjectConfig.json
$gameObjectConfig = @'
{
    "GameObjectUpdatePriority": []
}
'@

# MappedAction.json
$mappedAction = @'
{}
'@

# UTF-8（BOMなし）
$utf8NoBom = New-Object System.Text.UTF8Encoding($false)

# 各JSONファイルのパス
$sceneConfigPath = Join-Path $sceneDir "SceneConfig.json"
$gameObjectConfigPath = Join-Path $sceneDir "GameObjectConfig.json"
$mappedActionPath = Join-Path $sceneDir "MappedAction.json"

# JSONファイルを作成
[System.IO.File]::WriteAllText(
    $sceneConfigPath,
    $sceneConfig + [Environment]::NewLine,
    $utf8NoBom
)

[System.IO.File]::WriteAllText(
    $gameObjectConfigPath,
    $gameObjectConfig + [Environment]::NewLine,
    $utf8NoBom
)

[System.IO.File]::WriteAllText(
    $mappedActionPath,
    $mappedAction + [Environment]::NewLine,
    $utf8NoBom
)

Write-Host "シーンフォルダとJSONファイルを作成しました。" -ForegroundColor Green
Write-Host "作成先: $sceneDir" -ForegroundColor Green