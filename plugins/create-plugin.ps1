param ($name)

$pluginPath = "$PSScriptRoot/$name"
$assemblyName = $name.Replace("-", "_")
$productName = [cultureinfo]::GetCultureInfo("en-US").TextInfo.ToTitleCase($name.Replace("-", " "))
$pluginName = $productName.Replace(" ", "")

New-Item -ItemType Directory -Path $pluginPath

Set-Content -Path "$pluginPath/.gitignore" -Value @"
/*

!.gitignore
!$name.csproj
!Plugin.cs
"@

Set-Content -Path "$pluginPath/$name.csproj" -Value @"
<Project Sdk="Microsoft.NET.Sdk">
  <Import Project="../Plugin.Common.props" />

  <PropertyGroup>
    <AssemblyName>$assemblyName</AssemblyName>
    <Product>$productName</Product>
    <Version>0.0.0</Version>
  </PropertyGroup>

  <ItemGroup>
    <ProjectReference Include="../dodmodapi/dodmodapi.csproj" Private="false" />
  </ItemGroup>
  
  <Import Project="../Plugin.Common.targets" />
</Project>
"@

Set-Content -Path "$pluginPath/Plugin.cs" -Value @"
using BepInEx;

[BepInPlugin("$name", ThisPluginInfo.Name, ThisPluginInfo.Version)]
public class $pluginName : BaseUnityPlugin {

}
"@
