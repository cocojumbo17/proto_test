# ProtoLineDemo

Консольна C++ програма для Visual Studio 2022:
`PackLine()` пакує сирі координати лінії в protobuf → `ConsumeLine()` декодує байти і логує текстом.

## Структура
```
ProtoLineDemo.sln
ProtoLineDemo/
  ProtoLineDemo.vcxproj   — проєкт + крок генерації protoc
  vcpkg.json              — залежність: protobuf
  main.cpp                — PackLine / ConsumeLine / main
  proto/line.proto        — схема Point / Line
  generated/              — з'явиться після збирання (line.pb.h / line.pb.cc)
```

## Підготовка (один раз)

**Варіант А — vcpkg, що йде з Visual Studio 2022 (17.6+)**
1. Visual Studio Installer → Modify → Individual components → поставити **vcpkg package manager**.
2. Відкрити *Developer PowerShell for VS* у папці `ProtoLineDemo\` (де лежить vcpkg.json) і виконати:
   ```
   vcpkg x-update-baseline --add-initial-baseline
   vcpkg integrate install
   ```
   Перша команда допише `builtin-baseline` у vcpkg.json (вбудований у VS vcpkg без нього не працює).

**Варіант Б — свій vcpkg**
```
git clone https://github.com/microsoft/vcpkg C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
C:\vcpkg\vcpkg integrate install
```

## Збирання
Відкрити `ProtoLineDemo.sln` → конфігурація **x64** → Build (F7) → Run (Ctrl+F5).

Перше збирання довге (vcpkg компілює protobuf + abseil, кілька хвилин), далі все кешується.
Під час збирання `protoc.exe` з vcpkg генерує `generated\line.pb.*` автоматично; після правки `line.proto` вони перегенеруються.

## Приклад виводу
```
[13:40:01.123] [PACK] Packed line 'Test polyline' with 4 points into 95 bytes
[13:40:01.124] [RECV] Got 95 bytes: 0a 0d 54 65 73 74 ...
[13:40:01.124] [DECODE] Line name   : Test polyline
  color     : 0xFF8800FF
  width     : 2.500
  timestamp : 1764243601123 ms
  points    : 4
    #0  (0.000, 0.000)
    #1  (10.500, 4.250)
    ...
[13:40:01.124] [DEBUG] ShortDebugString: name: "Test polyline" points { x: 10.5 y: 4.25 } ...
```

## Якщо щось не так
- `protoc.exe not found` — vcpkg не інтегрований: Project → Properties → vcpkg → *Use Vcpkg* = Yes, *Use Vcpkg Manifest* = Yes.
- Можна вказати свій protoc: `msbuild /p:ProtocExe=C:\path\protoc.exe` (версія має збігатися з бібліотекою).
