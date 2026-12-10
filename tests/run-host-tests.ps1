param([string]$Compiler='g++')
$ErrorActionPreference='Stop'
$projectRoot=Split-Path -Parent $PSScriptRoot
$testOutput=Join-Path $projectRoot '.test-output'
New-Item -ItemType Directory -Force -Path $testOutput | Out-Null
$prefix=@()
if((Split-Path -Leaf $Compiler) -match '^zig(\.exe)?$'){$prefix=@('c++')}
foreach($name in @('storage','thermal','config','sensor','rtc')){
 $source=Join-Path $PSScriptRoot "${name}_test.cpp"
 $target=Join-Path $testOutput "${name}_test.exe"
 $arguments=$prefix+@('-std=c++11','-I',(Join-Path $PSScriptRoot 'stubs'),'-I',(Join-Path $projectRoot 'include'),'-I',(Join-Path $projectRoot '.pio\libdeps\s3_cam\ArduinoJson\src'),$source,'-o',$target)
 & $Compiler @arguments
 if($LASTEXITCODE -ne 0){throw "Kompilierung fehlgeschlagen: $name"}
 & $target
 if($LASTEXITCODE -ne 0){throw "Test fehlgeschlagen: $name"}
}
