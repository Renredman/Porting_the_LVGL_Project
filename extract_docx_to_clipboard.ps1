Add-Type -AssemblyName System.Windows.Forms
[System.Windows.Forms.Application]::EnableVisualStyles()
$ofd = New-Object System.Windows.Forms.OpenFileDialog
$ofd.Filter = "Word Documents (*.docx;*.doc)|*.docx;*.doc|All files (*.*)|*.*"
$ofd.InitialDirectory = [Environment]::GetFolderPath('Desktop')
$ofd.Multiselect = $false
if ($ofd.ShowDialog() -ne [System.Windows.Forms.DialogResult]::OK) {
    Write-Output "No file selected."
    exit 1
}
$path = $ofd.FileName
Write-Output "Selected: $path"
try {
    $word = New-Object -ComObject Word.Application
    $word.Visible = $false
    $doc = $word.Documents.Open($path, [ref]$false, [ref]$true)
    $text = $doc.Content.Text
    $doc.Close()
    $word.Quit()
    Set-Clipboard -Value $text
    $len = $text.Length
    Write-Output "Copied $len characters to clipboard. Paste into the Markitdown input box."
    Start-Sleep -Seconds 1
    exit 0
} catch {
    Write-Output "Error reading file: $_"
    if ($word) { try { $word.Quit() } catch {} }
    exit 2
}
