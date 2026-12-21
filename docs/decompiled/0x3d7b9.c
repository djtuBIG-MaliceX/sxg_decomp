// sub_3D7B9 @ 0x3d7b9 size 0x26
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3D7B9(int a1)
{
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

