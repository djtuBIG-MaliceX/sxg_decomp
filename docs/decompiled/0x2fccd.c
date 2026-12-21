// sub_2FCCD @ 0x2fccd size 0x16
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2FCCD(int a1)
{
  return *(_DWORD *)sub_2FC8E(a1, *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 8) + 24));
}

