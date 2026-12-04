# Genera los iconos de Epoch Launcher a partir de logo/epoch-logo-source.png.
#
# Produce: PNG cuadrados (logo/epoch-icon-N.png), el logo con texto para la
# documentacion, el .ico de Windows, el .icns de macOS y los SVG envoltorio.
# Los iconos llevan solo el emblema [/E] sobre un octogono oscuro, porque el
# texto no se lee a tamanos pequenos.
#
# Uso (desde cualquier directorio):
#   powershell.exe -NoProfile -ExecutionPolicy Bypass -File program_info/genicons.epoch.ps1

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

$root = $PSScriptRoot
$logoDir = Join-Path $root 'logo'
$sourcePath = Join-Path $logoDir 'epoch-logo-source.png'
if (-not (Test-Path $logoDir)) { New-Item -ItemType Directory -Path $logoDir | Out-Null }

# --- utilidades de pixeles (LockBits, orden B,G,R,A) ---
function Get-Pixels([System.Drawing.Bitmap]$bmp) {
    $rect = New-Object System.Drawing.Rectangle(0, 0, $bmp.Width, $bmp.Height)
    $data = $bmp.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::ReadOnly, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $stride = $data.Stride
    $bytes = New-Object byte[] ($stride * $bmp.Height)
    [Runtime.InteropServices.Marshal]::Copy($data.Scan0, $bytes, 0, $bytes.Length)
    $bmp.UnlockBits($data)
    return @{ Bytes = $bytes; Stride = $stride }
}

function Set-Pixels([System.Drawing.Bitmap]$bmp, [byte[]]$bytes) {
    $rect = New-Object System.Drawing.Rectangle(0, 0, $bmp.Width, $bmp.Height)
    $data = $bmp.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::WriteOnly, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    [Runtime.InteropServices.Marshal]::Copy($bytes, 0, $data.Scan0, $bytes.Length)
    $bmp.UnlockBits($data)
}

function Get-PngBytes([System.Drawing.Bitmap]$bmp) {
    $ms = New-Object System.IO.MemoryStream
    $bmp.Save($ms, [System.Drawing.Imaging.ImageFormat]::Png)
    $b = $ms.ToArray()
    $ms.Dispose()
    return , $b
}

function Get-AvgColor([hashtable]$px, [int]$w, [int]$h, [int]$x, [int]$y) {
    $r = 0; $g = 0; $b = 0; $n = 0
    for ($j = $y - 4; $j -le $y + 4; $j++) {
        for ($i = $x - 4; $i -le $x + 4; $i++) {
            if ($i -lt 0 -or $j -lt 0 -or $i -ge $w -or $j -ge $h) { continue }
            $o = $j * $px.Stride + $i * 4
            $b += $px.Bytes[$o]; $g += $px.Bytes[$o + 1]; $r += $px.Bytes[$o + 2]; $n++
        }
    }
    return [System.Drawing.Color]::FromArgb([int]($r / $n), [int]($g / $n), [int]($b / $n))
}

function Get-Hex([System.Drawing.Color]$c) { return ('#{0:X2}{1:X2}{2:X2}' -f $c.R, $c.G, $c.B) }

# --- 1. cargar ---
$src = New-Object System.Drawing.Bitmap($sourcePath)
$sw = $src.Width; $sh = $src.Height
$sp = Get-Pixels $src
if ($sp.Bytes[3] -ne 0) { throw "La imagen fuente no tiene fondo transparente" }

# --- 2. caja del octogono ---
$minX = $sw; $maxX = -1; $minY = $sh; $maxY = -1
for ($y = 0; $y -lt $sh; $y++) {
    $row = $y * $sp.Stride
    for ($x = 0; $x -lt $sw; $x++) {
        if ($sp.Bytes[$row + $x * 4 + 3] -gt 128) {
            if ($x -lt $minX) { $minX = $x }
            if ($x -gt $maxX) { $maxX = $x }
            if ($y -lt $minY) { $minY = $y }
            if ($y -gt $maxY) { $maxY = $y }
        }
    }
}
$H = $maxY - $minY
$cx = [int](($minX + $maxX) / 2)
Write-Host "Octogono: x $minX-$maxX, y $minY-$maxY"

# --- 3. banda del emblema ---
$counts = New-Object int[] $sh
for ($y = $minY; $y -le $maxY; $y++) {
    $row = $y * $sp.Stride
    $n = 0
    for ($x = $minX; $x -le $maxX; $x++) {
        $o = $row + $x * 4
        if ($sp.Bytes[$o + 3] -le 128) { continue }
        $bb = $sp.Bytes[$o]; $gg = $sp.Bytes[$o + 1]; $rr = $sp.Bytes[$o + 2]
        $mx = [Math]::Max($rr, [Math]::Max($gg, $bb)); $mn = [Math]::Min($rr, [Math]::Min($gg, $bb))
        if (($mx - $mn) -ge 30) { $n++ }
    }
    $counts[$y] = $n
}
$bandStart = -1
for ($y = $minY; $y -le $maxY; $y++) { if ($counts[$y] -ge 3) { $bandStart = $y; break } }
if ($bandStart -lt 0) { throw "No se encontro el emblema" }
$bandEnd = $maxY
$run = 0
for ($y = $bandStart; $y -le $maxY; $y++) {
    if ($counts[$y] -lt 3) {
        $run++
        if ($run -ge 15) { $bandEnd = $y - $run; break }
    } else {
        $run = 0
    }
}
$exMin = $sw; $exMax = -1
for ($y = $bandStart; $y -le $bandEnd; $y++) {
    $row = $y * $sp.Stride
    for ($x = $minX; $x -le $maxX; $x++) {
        $o = $row + $x * 4
        if ($sp.Bytes[$o + 3] -le 128) { continue }
        $bb = $sp.Bytes[$o]; $gg = $sp.Bytes[$o + 1]; $rr = $sp.Bytes[$o + 2]
        $mx = [Math]::Max($rr, [Math]::Max($gg, $bb)); $mn = [Math]::Min($rr, [Math]::Min($gg, $bb))
        if (($mx - $mn) -ge 30) {
            if ($x -lt $exMin) { $exMin = $x }
            if ($x -gt $exMax) { $exMax = $x }
        }
    }
}
$margin = 12
$ex0 = [Math]::Max(0, $exMin - $margin); $ex1 = [Math]::Min($sw - 1, $exMax + $margin)
$ey0 = [Math]::Max(0, $bandStart - $margin); $ey1 = [Math]::Min($sh - 1, $bandEnd + $margin)
Write-Host "Emblema: x $ex0-$ex1, y $ey0-$ey1"

# --- 4. extraer el emblema ---
$ew = $ex1 - $ex0 + 1; $eh = $ey1 - $ey0 + 1
$emblem = New-Object System.Drawing.Bitmap($ew, $eh, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$ep = New-Object byte[] ($ew * $eh * 4)
$eStride = $ew * 4
for ($y = 0; $y -lt $eh; $y++) {
    $srow = ($y + $ey0) * $sp.Stride
    $drow = $y * $eStride
    for ($x = 0; $x -lt $ew; $x++) {
        $so = $srow + ($x + $ex0) * 4
        $do = $drow + $x * 4
        $bb = $sp.Bytes[$so]; $gg = $sp.Bytes[$so + 1]; $rr = $sp.Bytes[$so + 2]; $aa = $sp.Bytes[$so + 3]
        $mx = [Math]::Max($rr, [Math]::Max($gg, $bb)); $mn = [Math]::Min($rr, [Math]::Min($gg, $bb))
        $k = [Math]::Min(1.0, [Math]::Max(0.0, (($mx - $mn) - 12) / 18.0))
        $ep[$do] = $bb; $ep[$do + 1] = $gg; $ep[$do + 2] = $rr
        $ep[$do + 3] = [byte][Math]::Round($k * $aa)
    }
}
Set-Pixels $emblem $ep

# --- 5. colores del octogono ---
$topColor = Get-AvgColor $sp $sw $sh $cx ([int]($minY + 0.12 * $H))
$bottomColor = Get-AvgColor $sp $sw $sh $cx ([int]($maxY - 0.08 * $H))
$rimColor = Get-AvgColor $sp $sw $sh $cx ($minY + 6)
Write-Host ("Colores: top {0} bottom {1} rim {2}" -f (Get-Hex $topColor), (Get-Hex $bottomColor), (Get-Hex $rimColor))

# --- 6. icono cuadrado ---
function New-EpochIcon([int]$S) {
    $bmp = New-Object System.Drawing.Bitmap($S, $S, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $g.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
    $g.Clear([System.Drawing.Color]::Transparent)

    if ($S -le 24) { $m = [single]0; $frac = 0.78; $border = $false }
    else { $m = [single](0.03 * $S); $frac = 0.66; $border = $true }
    $Q = [single]($S - 2 * $m)
    $c = [single]($Q * 0.2929)
    $pts = [System.Drawing.PointF[]]@(
        (New-Object System.Drawing.PointF(($m + $c), $m)),
        (New-Object System.Drawing.PointF(($m + $Q - $c), $m)),
        (New-Object System.Drawing.PointF(($m + $Q), ($m + $c))),
        (New-Object System.Drawing.PointF(($m + $Q), ($m + $Q - $c))),
        (New-Object System.Drawing.PointF(($m + $Q - $c), ($m + $Q))),
        (New-Object System.Drawing.PointF(($m + $c), ($m + $Q))),
        (New-Object System.Drawing.PointF($m, ($m + $Q - $c))),
        (New-Object System.Drawing.PointF($m, ($m + $c)))
    )
    $rectF = New-Object System.Drawing.RectangleF($m, $m, $Q, $Q)
    $brush = New-Object System.Drawing.Drawing2D.LinearGradientBrush($rectF, $topColor, $bottomColor, [System.Drawing.Drawing2D.LinearGradientMode]::Vertical)
    $g.FillPolygon($brush, $pts)
    if ($border) {
        $pen = New-Object System.Drawing.Pen($rimColor, [single][Math]::Max(1.0, $Q * 0.012))
        $pen.LineJoin = [System.Drawing.Drawing2D.LineJoin]::Miter
        $g.DrawPolygon($pen, $pts)
        $pen.Dispose()
    }
    $dw = [int][Math]::Round($frac * $Q)
    $dh = [int][Math]::Round($dw * $emblem.Height / $emblem.Width)
    $dx = [int][Math]::Round(($S - $dw) / 2.0)
    $dy = [int][Math]::Round(($S - $dh) / 2.0)
    $ia = New-Object System.Drawing.Imaging.ImageAttributes
    $ia.SetWrapMode([System.Drawing.Drawing2D.WrapMode]::TileFlipXY)
    $dest = New-Object System.Drawing.Rectangle($dx, $dy, $dw, $dh)
    $g.DrawImage($emblem, $dest, 0, 0, $emblem.Width, $emblem.Height, [System.Drawing.GraphicsUnit]::Pixel, $ia)
    $ia.Dispose(); $brush.Dispose(); $g.Dispose()
    return , $bmp
}

# --- 7. salidas ---
$icons = @{}
foreach ($n in 16, 24, 32, 48, 64, 128, 256, 512, 1024) {
    $bmp = New-EpochIcon $n
    $bmp.Save((Join-Path $logoDir "epoch-icon-$n.png"), [System.Drawing.Imaging.ImageFormat]::Png)
    $icons[$n] = Get-PngBytes $bmp
    if ($n -lt 256) { $icons["px$n"] = Get-Pixels $bmp }
    $bmp.Dispose()
}
Copy-Item (Join-Path $logoDir 'epoch-icon-256.png') (Join-Path $root 'cl.fdzuniga.EpochLauncher_256.png') -Force

# logo completo con texto
$bw = $maxX - $minX + 1; $bh = $maxY - $minY + 1
$side = [Math]::Max($bw, $bh)
$sq = New-Object System.Drawing.Bitmap($side, $side, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$g = [System.Drawing.Graphics]::FromImage($sq)
$g.Clear([System.Drawing.Color]::Transparent)
$g.DrawImage($src, (New-Object System.Drawing.Rectangle([int](($side - $bw) / 2), [int](($side - $bh) / 2), $bw, $bh)), $minX, $minY, $bw, $bh, [System.Drawing.GraphicsUnit]::Pixel)
$g.Dispose()
$full = New-Object System.Drawing.Bitmap(512, 512, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$g = [System.Drawing.Graphics]::FromImage($full)
$g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
$g.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
$g.Clear([System.Drawing.Color]::Transparent)
$g.DrawImage($sq, (New-Object System.Drawing.Rectangle(0, 0, 512, 512)))
$g.Dispose()
$full.Save((Join-Path $logoDir 'epoch-logo-512.png'), [System.Drawing.Imaging.ImageFormat]::Png)
$full.Dispose(); $sq.Dispose()

# .ico (16-256; 256 en PNG, el resto en DIB)
$sizes = 16, 24, 32, 48, 64, 128, 256
$datas = @()
foreach ($s in $sizes) {
    if ($s -eq 256) {
        $datas += , ([byte[]]$icons[256])
        continue
    }
    $px = $icons["px$s"]
    $maskRow = [int]([Math]::Ceiling($s / 32.0) * 4)
    $maskSize = $maskRow * $s
    $ms = New-Object System.IO.MemoryStream
    $bw2 = New-Object System.IO.BinaryWriter($ms)
    $bw2.Write([uint32]40); $bw2.Write([int32]$s); $bw2.Write([int32](2 * $s))
    $bw2.Write([uint16]1); $bw2.Write([uint16]32); $bw2.Write([uint32]0)
    $bw2.Write([uint32]($s * $s * 4 + $maskSize))
    $bw2.Write([uint32]0); $bw2.Write([uint32]0); $bw2.Write([uint32]0); $bw2.Write([uint32]0)
    for ($y = $s - 1; $y -ge 0; $y--) {
        $bw2.Write($px.Bytes, $y * $px.Stride, $s * 4)
    }
    $bw2.Write((New-Object byte[] $maskSize))
    $bw2.Flush()
    $datas += , ($ms.ToArray())
    $bw2.Dispose()
}
$ms = New-Object System.IO.MemoryStream
$w = New-Object System.IO.BinaryWriter($ms)
$w.Write([uint16]0); $w.Write([uint16]1); $w.Write([uint16]$sizes.Count)
$offset = 6 + 16 * $sizes.Count
for ($i = 0; $i -lt $sizes.Count; $i++) {
    $s = $sizes[$i]
    $dim = if ($s -eq 256) { 0 } else { $s }
    $w.Write([byte]$dim); $w.Write([byte]$dim); $w.Write([byte]0); $w.Write([byte]0)
    $w.Write([uint16]1); $w.Write([uint16]32)
    $w.Write([uint32]$datas[$i].Length); $w.Write([uint32]$offset)
    $offset += $datas[$i].Length
}
foreach ($d in $datas) { $w.Write([byte[]]$d) }
$w.Flush()
[IO.File]::WriteAllBytes((Join-Path $root 'epochlauncher.ico'), $ms.ToArray())
$w.Dispose()

# .icns (big-endian)
function Get-BE32([uint32]$v) {
    return , ([byte[]]@((($v -shr 24) -band 255), (($v -shr 16) -band 255), (($v -shr 8) -band 255), ($v -band 255)))
}
$entries = @(@('ic07', 128), @('ic08', 256), @('ic09', 512), @('ic10', 1024))
$body = New-Object System.IO.MemoryStream
foreach ($e in $entries) {
    $png = [byte[]]$icons[$e[1]]
    $t = [Text.Encoding]::ASCII.GetBytes($e[0])
    $body.Write($t, 0, 4)
    $l = Get-BE32 ([uint32](8 + $png.Length))
    $body.Write($l, 0, 4)
    $body.Write($png, 0, $png.Length)
}
$icns = New-Object System.IO.MemoryStream
$h = [Text.Encoding]::ASCII.GetBytes('icns')
$icns.Write($h, 0, 4)
$l = Get-BE32 ([uint32](8 + $body.Length))
$icns.Write($l, 0, 4)
$bb2 = $body.ToArray()
$icns.Write($bb2, 0, $bb2.Length)
[IO.File]::WriteAllBytes((Join-Path $root 'epochlauncher.icns'), $icns.ToArray())

# SVG envoltorio
$b64 = [Convert]::ToBase64String([byte[]]$icons[512])
$svg = '<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="512" height="512" viewBox="0 0 512 512"><title>Epoch Launcher</title><image width="512" height="512" xlink:href="data:image/png;base64,' + $b64 + '"/></svg>'
$utf8 = New-Object Text.UTF8Encoding $false
foreach ($rel in 'cl.fdzuniga.EpochLauncher.svg', '../launcher/resources/multimc/scalable/launcher.svg', '../launcher/resources/breeze_light/scalable/launcher.svg') {
    $p = [IO.Path]::GetFullPath((Join-Path $root $rel))
    [IO.File]::WriteAllText($p, $svg, $utf8)
}

# --- 8. limpieza y resumen ---
$emblem.Dispose(); $src.Dispose()
Write-Host "Archivos generados:"
Get-ChildItem $logoDir -Filter 'epoch-*' | ForEach-Object { Write-Host ("  {0} ({1} bytes)" -f $_.FullName, $_.Length) }
foreach ($f in 'cl.fdzuniga.EpochLauncher_256.png', 'cl.fdzuniga.EpochLauncher.svg', 'epochlauncher.ico', 'epochlauncher.icns') {
    $fi = Get-Item (Join-Path $root $f)
    Write-Host ("  {0} ({1} bytes)" -f $fi.FullName, $fi.Length)
}
