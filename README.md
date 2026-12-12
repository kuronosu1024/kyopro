基本的に自分で使う用に作ったライブラリどもです AIの手が混じってるところもぼちぼち<br>
各コンテストのルール内で自由に使用可能です (Atcoderのコンテストでは出典の明記が必要です)<br>
コンテスト外とか、特に制限がない場合は何してもいい(CC0)です（ただし、責任は負いません）<br>
動作しないorバグなどあれば何かしらの手段(issues/twitter/discord etc...)で連絡くれると助かる<br>
<br> 
このライブラリの基本理念は<br>
① 自分のほしいものを入れる<br>
② 拡張性を頑張る<br>
③ 余裕があれば高速化<br>
<br>
...なので、定数倍の高速化は基本的にしない方針です(拡張性を優先します)<br>
<br>
verification-helperで自動生成されたページがあります：(これです)
ただし、基本的に使い方はにしか書いてないので、必要なら<a href= "https://kuronosu1024.github.io/about/">https://kuronosu1024.github.io/about/</a>を見てください

<h2>基本的な約束事</h2>
<ul>
    <li>検証は全てGCCのC++23のみでやってます</li>
    <li>制約で断りのない限り<code>T</code>には基本的にどんな型でも入れられるが、<code>T()</code>が定義されてないとエラー吐く可能性が高いです</li>
    <li>引数などがユーグリッド整域であることを要求するとき、/,%演算子が適切に実装されている(演算結果のノルムが真に小さくなる)必要があります</li>
    <li>断りのない限り、indexは0-indexedです</li>
    <li>断りのない限り、\(n\) は要素数です</li>
    <li>\(0^0 = 1\)</li>
</ul>

[![Actions Status](https://github.com/kuronosu1024/libs/workflows/verify/badge.svg)](https://github.com/kuronosu1024/libs/actions)
