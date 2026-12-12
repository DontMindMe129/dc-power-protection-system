# Mở file docx do pandoc tạo bằng Word: cột đầu mỗi bảng vừa nội dung, các cột còn lại chia
# phần còn lại của khổ trang theo tỉ lệ pandoc đặt. Lưu lại docx; nếu có -Pdf thì xuất thêm PDF.
param([string]$Docx, [string]$Pdf)
$w = New-Object -ComObject Word.Application
$w.Visible = $false
try {
    $d = $w.Documents.Open($Docx)
    $ps = $d.PageSetup
    $usable = $ps.PageWidth - $ps.LeftMargin - $ps.RightMargin
    foreach ($t in $d.Tables) {
        $n = $t.Columns.Count
        $orig = @(); for ($i = 1; $i -le $n; $i++) { $orig += $t.Columns.Item($i).Width }
        $t.Columns.Item(1).AutoFit()            # cột mã/ký hiệu vừa nội dung
        $t.AllowAutoFit = $false
        $w1 = $t.Columns.Item(1).Width
        $rest = 0; for ($i = 1; $i -lt $n; $i++) { $rest += $orig[$i] }
        for ($i = 2; $i -le $n; $i++) {          # các cột còn lại chia phần còn lại theo tỉ lệ cũ
            $t.Columns.Item($i).Width = $orig[$i - 1] * ($usable - $w1) / $rest
        }
    }
    $d.Save()
    if ($Pdf) { $d.SaveAs2([ref]$Pdf, [ref]17) }
    "tables: " + $d.Tables.Count + ", pages: " + $d.ComputeStatistics(2)
    $d.Close([ref]0)
} finally { $w.Quit() }
