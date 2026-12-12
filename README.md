# Fundamentals

[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org)
[![C#](https://img.shields.io/badge/C%23-239120?style=for-the-badge&logo=csharp&logoColor=white)](https://learn.microsoft.com/en-us/dotnet/csharp/)
[![TypeScript](https://img.shields.io/badge/TypeScript-007ACC?style=for-the-badge&logo=typescript&logoColor=white)](https://www.typescriptlang.org/)

![Yamato Daiwa Express Extensions](https://github.com/user-attachments/assets/d4b32f70-0e2c-4ce0-af8b-0ac408b61561)

> [!NOTE]
> This is the README of **Fundamentals** *monorepo*, not of a package for specific language.

Fundamental constants and enumerations.

Some of their values are commonly known, for example, the `HOURS_COUNT_IN_STELLAR_DAY` is **24** and 
  `MAXIMAL_DAYS_IN_MONTH` is **31**.
However, without being stored in the constants with clear names, it will be the 
  [magic numbers](https://en.wikipedia.org/wiki/Magic_number_(programming)).
Such constants should even be available out of the box in programming languages but actually most of them are not, 
  and it is why **Fundamentals** libraries exists.

+ ECMAScript
  + [Core](ECMAScript/Core)
  + [Localizations](ECMAScript/Localizations)
+ C#
  + [Core](CSharp/Core)
  + [Localizations](CSharp/Localizations)
+ C++
  + [Core](CPP/Core)
  + [Localizations](CPP/Localizations)


# Comparison
## Computer Networking
### Constants
#### HTTP Default Port

<dl>
  
  <dt>Name</dt>
  <dd>HTTP_DEFAULT_PORT</dd>
  
  <dt>Types</dt>
  <dd>
    <dl>
      <dt>ECMAScript</dt>  
      <dd>number</dd>  
      <dt>C#</dt>  
      <dd>ushort</dd>
      <dt>C++</dt>  
      <dd>std::uint8_t</dd>
    </dl>
  </dd>
  
  <dt>Value</dt>
  <dd>80</dd>

</dl>


#### HTTPS Default Port

<dl>
  
  <dt>Name</dt>
  <dd>HTTPS_DEFAULT_PORT</dd>
  
  <dt>Types</dt>
  <dd>
    <dl>
      <dt>ECMAScript</dt>  
      <dd>number</dd>  
      <dt>C#</dt>  
      <dd>ushort</dd>
      <dt>C++</dt>  
      <dd>std::uint8_t</dd>
    </dl>
  </dd>
  
  <dt>Value</dt>
  <dd>443</dd>

</dl>


#### Network Port Minimal Value

<dl>
  
  <dt>Name</dt>
  <dd>NETWORK_PORT_MINIMAL_VALUE</dd>
  
  <dt>Types</dt>
  <dd>
    <dl>
      <dt>ECMAScript</dt>  
      <dd>number</dd>  
      <dt>C#</dt>  
      <dd>ushort</dd>
      <dt>C++</dt>  
      <dd>std::uint8_t</dd>
    </dl>
  </dd>
  
  <dt>Value</dt>
  <dd>1</dd>

</dl>


#### Network Port Maximal Value

<dl>
  
  <dt>Name</dt>
  <dd>NETWORK_PORT_MAXIMAL_VALUE</dd>
  
  <dt>Types</dt>
  <dd>
    <dl>
      <dt>ECMAScript</dt>  
      <dd>number</dd>  
      <dt>C#</dt>  
      <dd>ushort</dd>
      <dt>C++</dt>  
      <dd>std::uint16_t</dd>
    </dl>
  </dd>
  
  <dt>Value</dt>
  <dd>65535</dd>

</dl>



### Enumerations
#### HTTP Status Codes Enumeration

|   | ECMAScript  | C#   | C++  |
|---|---|---|---|
| Name   | `HTTP_StatusCodes`  |   |   |
| Implementation  | TypeScript `enum`  |   |   |
| Note  |   |   |   |