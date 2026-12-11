param(
    [string]$Document = (Join-Path $PSScriptRoot '..\report\Bao_cao_KMeans_OpenMP.docx')
)
# Export the same DOCX after updating fields. Requires Microsoft Word on Windows.
$ErrorActionPreference = 'Stop'
$documentPath = (Resolve-Path -LiteralPath $Document).Path
$pdfPath = [System.IO.Path]::ChangeExtension($documentPath, '.pdf')
$wordApp = $null
$wordDocument = $null
try {
    $wordApp = New-Object -ComObject Word.Application
    $wordApp.Visible = $false
    $wordApp.DisplayAlerts = 0
    $wordDocument = $wordApp.Documents.Open($documentPath, $false, $false)
    # Keep tables within the text width; a smaller table font preserves legibility.
    foreach ($table in $wordDocument.Tables) {
        $table.AutoFitBehavior(2)
        $table.Range.Font.Size = 10.5
        $table.Rows.AllowBreakAcrossPages = 0
        $table.Rows.Item(1).HeadingFormat = -1
    }
    $wordDocument.Styles.Item(-2).ParagraphFormat.PageBreakBefore = -1
    $wordDocument.Repaginate()
    [void]$wordDocument.Fields.Update()
    foreach ($toc in $wordDocument.TablesOfContents) { $toc.Update() }
    $wordDocument.Repaginate()
    foreach ($toc in $wordDocument.TablesOfContents) { $toc.UpdatePageNumbers() }
    $wordDocument.Save()
    $wordDocument.ExportAsFixedFormat($pdfPath, 17)
    Write-Output ('PDF: ' + $pdfPath)
    Write-Output ('Pages: ' + $wordDocument.ComputeStatistics(2))
} finally {
    if ($wordDocument) { $wordDocument.Close($false) }
    if ($wordApp) { $wordApp.Quit() }
}
