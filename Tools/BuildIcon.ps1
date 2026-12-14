# AppIcon.xamlからWindows用のアイコンを生成する
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName PresentationCore, PresentationFramework, WindowsBase

$assets = Join-Path (Split-Path -Parent $PSScriptRoot) 'assets'
$xaml = Get-Content -LiteralPath (Join-Path $assets 'AppIcon.xaml') -Raw -Encoding UTF8
$view = [System.Windows.Markup.XamlReader]::Parse($xaml)

$extent = 1024
$view.Measure([System.Windows.Size]::new($extent, $extent))
$view.Arrange([System.Windows.Rect]::new(0, 0, $extent, $extent))

$bitmap = [System.Windows.Media.Imaging.RenderTargetBitmap]::new(
    $extent, $extent, 96, 96, [System.Windows.Media.PixelFormats]::Pbgra32)
$bitmap.Render($view)

# ICOの各エントリに透明度を保持したPNGデータを格納する
$sizes = 16, 20, 24, 28, 32, 36, 40, 48, 60, 64, 72, 80, 96, 128, 256
$frames = foreach ($size in $sizes) {
    $scale = [System.Windows.Media.ScaleTransform]::new($size / $extent, $size / $extent)
    $image = [System.Windows.Media.Imaging.TransformedBitmap]::new($bitmap, $scale)

    $encoder = [System.Windows.Media.Imaging.PngBitmapEncoder]::new()
    $encoder.Frames.Add([System.Windows.Media.Imaging.BitmapFrame]::Create($image))
    $buffer = [System.IO.MemoryStream]::new()
    $encoder.Save($buffer)
    [PSCustomObject]@{ Size = $size; Data = $buffer.ToArray() }
    $buffer.Dispose()
}

$file = [System.IO.MemoryStream]::new()
$writer = [System.IO.BinaryWriter]::new($file)
try {
    $writer.Write([uint16]0)
    $writer.Write([uint16]1)
    $writer.Write([uint16]$frames.Count)

    $offset = 6 + 16 * $frames.Count
    foreach ($frame in $frames) {
        # 一辺が256ピクセルの場合は寸法を0と記録する
        $writer.Write([byte]($frame.Size % 256))
        $writer.Write([byte]($frame.Size % 256))
        $writer.Write([uint16]0)
        $writer.Write([uint16]1)
        $writer.Write([uint16]32)
        $writer.Write([uint32]$frame.Data.Length)
        $writer.Write([uint32]$offset)
        $offset += $frame.Data.Length
    }

    foreach ($frame in $frames) {
        $writer.Write($frame.Data)
    }

    [System.IO.File]::WriteAllBytes((Join-Path $assets 'Ouchi.ico'), $file.ToArray())
} finally {
    $writer.Dispose()
    $file.Dispose()
}
