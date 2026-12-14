[CmdletBinding(DefaultParameterSetName = 'Build')]
param(
    [Parameter(ParameterSetName = 'Build')]
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',

    [Parameter(ParameterSetName = 'Build')]
    [switch]$Tests,

    [Parameter(ParameterSetName = 'Build')]
    [switch]$RunTests,

    [Parameter(ParameterSetName = 'Clean', Mandatory)]
    [switch]$Clean
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (!(Test-Path -LiteralPath $vswhere)) {
    throw "Could not find vswhere.exe at '$vswhere'. Install or repair Visual Studio Installer."
}

# VS Codeの起動方法にかかわらず、C++のビルドに使えるMSBuildを探す
$msbuild = & $vswhere -latest -products '*' -version '[18.11,)' `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find 'MSBuild\Current\Bin\MSBuild.exe' |
    Select-Object -First 1
if (!$msbuild) {
    throw 'Install Visual Studio 2026 version 18.11 or later with the "Desktop development with C++" workload.'
}

$project = Join-Path $root 'Ouchi.vcxproj'
$commonOptions = @('/nologo', '/v:minimal', '/p:Platform=x64')

if ($Clean) {
    # アプリとテストで出力先が異なるため、構成ごとに両方をクリーンする
    foreach ($config in 'Debug', 'Release') {
        foreach ($isTest in $false, $true) {
            $target = if ($isTest) { 'OuchiTests' } else { 'Ouchi' }
            Write-Host "Cleaning the $config build of $target..."

            & $msbuild $project @commonOptions /t:Clean "/p:Configuration=$config" "/p:OuchiTests=$isTest"
            if ($LASTEXITCODE -ne 0) {
                exit $LASTEXITCODE
            }
        }
    }
    exit 0
}

$buildTests = $Tests -or $RunTests
& $msbuild $project @commonOptions /restore "/p:Configuration=$Configuration" "/p:OuchiTests=$buildTests"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

if ($RunTests) {
    & (Join-Path $root "bin\Tests\$Configuration\OuchiTests.exe")
    exit $LASTEXITCODE
}
