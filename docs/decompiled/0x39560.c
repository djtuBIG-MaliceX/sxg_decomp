// sub_39560 @ 0x39560 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39560(int a1)
{
  int result; // eax

  result = *(_DWORD *)(a1 + 36);
  ++*(_WORD *)(result + 196);
  ++*(_WORD *)(result + 198);
  *(_BYTE *)(a1 + 8) = 1;
  *(_BYTE *)(a1 + 7) = 1;
  return result;
}

