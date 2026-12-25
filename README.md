# MantineSurfSearch

初期seedからマンタインサーフの良い波を探索するソフトウェアです。  
初期seedの特定や現在の消費数を求めるのは[3DS RNG Tool](https://github.com/wwwwwwzx/3DSRNGTool)などを利用してください。  


## 項目の説明

- 初期seed: 初期seedを16進数で入力。   
- 探索消費数上限: 探索する消費数の上限を入力（< 10^7）。ここに入力された整数をNとして、探索にかかる時間計算量はO(N)です。  
- 前後表示数: 探索結果表で選択した消費数の前後の結果を表示する数を入力（ズレの検証用）。ここに入力された整数をMとすると、前後消費結果の表示にかかる時間計算量はO(M)です。  
- ロス上限: 低波・高波のロス上限は、それぞれ1回の低波・高波で最長から短くなった分（=ロス、/frame）を許容する上限。総ロス上限は1コース全体でのロスの合計の許容上限。  

以上を入力してコースを選択し、計算ボタンを押すと探索結果に良い波の候補が表示されます。  

探索結果の表で、総長は「${コース全体の長さ}(-${総ロス})」、波の項目は「${波長}(-${その波のロス})」が表されます。一番左の消費数が、その波に乗るために消費すべき乱数です。  

右の前後表のΔは、目標の波の消費数を0として、そこから消費がA回少なければ-A、多ければAが表示されます。  


## macOS版について
テスト環境が無いので動作未検証です。私はChatGPTを信じている。


## Linux版について
追加で以下をインストールしてください:  
- libopengl0
- libxcb-cursor0
- libxkbcommon-x11-0
- libxcb-icccm4
- libxcb-keysyms1
- libxcb-shape0
- libxcb-xkb1
- fonts-noto-cjk


## License and Copyright

### Original Code

The original source code of MantineSurfSearch is licensed under the MIT License.

Copyright (c) 2026 Anago

You are free to use, modify, distribute, and sublicense the original code, including for commercial purposes, subject to the terms of the MIT License.

See [LICENSE](LICENSE) for the full license text.

### Third-Party Software

This project uses the following third-party software:

| Software | Version | License |
|---|---|---|
| Qt | 6.12.1 | GNU Lesser General Public License v3.0 (LGPLv3) and other applicable licenses |
| SFMT (SIMD-oriented Fast Mersenne Twister) | 1.5.1 | Modified BSD 3-Clause License |

The original license texts for third-party software are provided in the [`LICENSES/`](LICENSES/) directory.

#### Qt

This application uses the Qt framework, developed by The Qt Company Ltd. and other contributors.

- Version: 6.12.1
- Modules used: Qt Widgets, Qt Concurrent
- License: LGPLv3 and other applicable licenses for individual components.

This application dynamically links against Qt libraries.

For further information about Qt licensing, please refer to:

- [Qt Licensing](https://doc.qt.io/qt-6.12/licensing.html)
- [Qt Open Source License Obligations](https://www.qt.io/development/open-source-lgpl-obligations)

The applicable license texts and information about obtaining the corresponding Qt source code are provided separately.

#### SFMT

This project uses SFMT (SIMD-oriented Fast Mersenne Twister), developed by Mutsuo Saito and Makoto Matsumoto.

- Version: 1.5.1
- Copyright (C) 2006, 2007 Mutsuo Saito, Makoto Matsumoto and Hiroshima University.
- Copyright (C) 2012 Mutsuo Saito, Makoto Matsumoto, Hiroshima University and The University of Tokyo.
- License: Modified BSD 3-Clause License.

The original source code is available at:

- [SFMT Official Website](https://www.math.sci.hiroshima-u.ac.jp/m-mat/MT/SFMT/index-jp.html)

See [`LICENSES/SFMT-LICENSE.txt`](LICENSES/SFMT-LICENSE.txt) for the complete license text.

### Disclaimer

This software is provided "as is", without warranty of any kind. See the respective license texts for details.