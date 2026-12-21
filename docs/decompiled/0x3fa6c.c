// sub_3FA6C @ 0x3fa6c size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FA6C(int a1)
{
  *(_DWORD *)(a1 + 280) = a1 + 330;
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  return 1;
}

