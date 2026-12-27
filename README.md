## rat compiler suite [![test (ubuntu-latest)](https://github.com/hexratcc/rat/actions/workflows/test_ubuntu_latest.yml/badge.svg)](https://github.com/hexratcc/rat/actions/workflows/test_ubuntu_latest.yml)

rat is a simple, [handmade](https://handmade.network/manifesto), and *relatively* minimal compiler suite (including a [C99 frontend](./src/compiler/), a simple [linker](./src/linker/), and a [Sea of Nodes](https://en.wikipedia.org/wiki/Sea_of_nodes) [backend](./src/backend/)).

- [Documentation](./docs/README.md)
- [VS Code extension](https://marketplace.visualstudio.com/items?itemName=hexratcc.rat-syntax-highlighting)

### running
```shell
$ git clone --recursive https://github.com/hexratcc/rat
$ cd rat
$ make
$ make test
$ make bench
```

### benchmarks ([`322b8ea6`](https://github.com/hexratcc/rat/commit/322b8ea6b5ee28ead940dc8af3c17cb29c485b40), [LLVM 21.1.8](https://github.com/llvm/llvm-project/releases/tag/llvmorg-21.1.8), Threadripper PRO 5995WX)

<table>
<tr><th rowspan="2" width="200">suite</th><th colspan="2">runtime (s)</th><th colspan="2">compile time (s)</th><th colspan="2">throughput (klines/s)</th></tr>
<tr><th width="200">rat</th><th width="200">clang</th><th width="200">rat</th><th width="200">clang</th><th width="200">rat</th><th width="200">clang</th></tr>
<tr><td><a href="https://salsa.debian.org/benchmarksgame-team/benchmarksgame">benchgame</a></td><td align="right">1.19</td><td align="right">1.08</td><td align="right">0.023</td><td align="right">0.46</td><td align="right">43</td><td align="right">2.1</td></tr>
<tr><td><a href="https://gitlab.com/bzip2/bzip2">bzip2</a></td><td align="right">1.29</td><td align="right">1.11</td><td align="right">0.079</td><td align="right">1.25</td><td align="right">81</td><td align="right">5.1</td></tr>
<tr><td><a href="https://github.com/jtsiomb/c-ray">c-ray</a></td><td align="right">2.84</td><td align="right">1.93</td><td align="right">0.007</td><td align="right">0.10</td><td align="right">71</td><td align="right">4.9</td></tr>
<tr><td><a href="https://github.com/eembc/coremark">coremark</a></td><td align="right">3.82</td><td align="right">3.43</td><td align="right">0.020</td><td align="right">0.36</td><td align="right">123</td><td align="right">6.7</td></tr>
<tr><td><a href="https://github.com/eembc/coremark-pro">coremark-pro</a></td><td align="right">1.07</td><td align="right">0.98</td><td align="right">0.84</td><td align="right">6.99</td><td align="right">198</td><td align="right">24</td></tr>
<tr><td><a href="https://github.com/embench/embench-iot">embench</a></td><td align="right">0.57</td><td align="right">0.42</td><td align="right">0.26</td><td align="right">3.91</td><td align="right">84</td><td align="right">5.5</td></tr>
<tr><td><a href="https://github.com/libtom/libtommath">libtommath</a></td><td align="right">1.74</td><td align="right">1.32</td><td align="right">0.56</td><td align="right">6.61</td><td align="right">21</td><td align="right">1.7</td></tr>
<tr><td><a href="https://github.com/yaml/libyaml">libyaml</a></td><td align="right">1.09</td><td align="right">0.64</td><td align="right">0.12</td><td align="right">1.64</td><td align="right">88</td><td align="right">6.5</td></tr>
<tr><td><a href="https://github.com/llvm/llvm-test-suite/tree/main/SingleSource/Benchmarks">llvm-bench</a></td><td align="right">1.42</td><td align="right">1.14</td><td align="right">0.032</td><td align="right">0.60</td><td align="right">86</td><td align="right">4.6</td></tr>
<tr><td><a href="https://github.com/lua/lua">lua</a></td><td align="right">1.08</td><td align="right">0.51</td><td align="right">0.29</td><td align="right">3.75</td><td align="right">90</td><td align="right">6.9</td></tr>
<tr><td><a href="https://github.com/lz4/lz4">lz4</a></td><td align="right">1.44</td><td align="right">0.56</td><td align="right">0.068</td><td align="right">2.00</td><td align="right">128</td><td align="right">4.3</td></tr>
<tr><td><a href="https://github.com/Mbed-TLS/mbedtls">mbedtls</a></td><td align="right">1.18</td><td align="right">0.54</td><td align="right">0.50</td><td align="right">5.00</td><td align="right">99</td><td align="right">9.9</td></tr>
<tr><td><a href="https://github.com/LoupVaillant/Monocypher">monocypher</a></td><td align="right">0.83</td><td align="right">0.53</td><td align="right">0.044</td><td align="right">0.77</td><td align="right">85</td><td align="right">4.9</td></tr>
<tr><td><a href="https://github.com/MatthiasJReisinger/PolyBenchC-4.2.1">polybench</a></td><td align="right">1.43</td><td align="right">1.27</td><td align="right">0.14</td><td align="right">2.45</td><td align="right">92</td><td align="right">5.2</td></tr>
<tr><td><a href="https://math.nist.gov/scimark2/">scimark2</a></td><td align="right">0.85</td><td align="right">0.60</td><td align="right">0.019</td><td align="right">0.36</td><td align="right">46</td><td align="right">2.4</td></tr>
<tr><td><a href="https://github.com/ucb-bar/berkeley-softfloat-3">softfloat</a></td><td align="right">2.10</td><td align="right">0.92</td><td align="right">1.66</td><td align="right">17.34</td><td align="right">37</td><td align="right">3.6</td></tr>
<tr><td><a href="https://sqlite.org/">sqlite</a></td><td align="right">1.67</td><td align="right">1.13</td><td align="right">0.68</td><td align="right">11.42</td><td align="right">354</td><td align="right">21</td></tr>
<tr><td><a href="https://github.com/wren-lang/wren">wren</a></td><td align="right">0.18</td><td align="right">0.15</td><td align="right">0.16</td><td align="right">2.18</td><td align="right">73</td><td align="right">5.4</td></tr>
<tr><td><a href="https://github.com/madler/zlib">zlib</a></td><td align="right">1.38</td><td align="right">1.29</td><td align="right">0.11</td><td align="right">1.46</td><td align="right">88</td><td align="right">6.7</td></tr>
<tr><td><a href="https://github.com/facebook/zstd">zstd</a></td><td align="right">1.47</td><td align="right">0.86</td><td align="right">0.69</td><td align="right">9.84</td><td align="right">64</td><td align="right">4.5</td></tr>
<tr><td><b>all</b></td><td align="right">28.64</td><td align="right">20.41</td><td align="right">6.30</td><td align="right">78.49</td><td align="right">110</td><td align="right">8.8</td></tr>
</table>
