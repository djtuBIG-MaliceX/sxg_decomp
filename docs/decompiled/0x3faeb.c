// sub_3FAEB @ 0x3faeb size 0x24
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3FAEB(int a1)
{
  int v1; // ecx

  v1 = *(_DWORD *)(a1 + 272);
  *(_DWORD *)(a1 + 280) = byte_CF18E;
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(v1 + 12);
  return 1;
}

