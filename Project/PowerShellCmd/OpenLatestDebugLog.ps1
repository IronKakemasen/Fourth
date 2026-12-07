# スクリプトの配置場所を基準にログフォルダーを指定
$logFolder = Join-Path $PSScriptRoot "..\Log\DebugLog"

# 一番新しい .log ファイルを探す
$latestLog = Get-ChildItem -Path $logFolder -Filter "*.log" -File -ErrorAction SilentlyContinue |
             Sort-Object LastWriteTime -Descending |
             Select-Object -First 1

# ファイルが見つかったら開く
if ($latestLog) {
    Invoke-Item $latestLog.FullName
} else {
    # 見つからない場合は警告を表示して3秒待ってから終了
    Write-Warning "【エラー】$logFolder に .log ファイルが見つかりませんでした。"
    Start-Sleep -Seconds 3
}