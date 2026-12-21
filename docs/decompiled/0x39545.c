// sub_39545 @ 0x39545 size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39545(int a1)
{
  int result; // eax

  if ( *(_BYTE *)(a1 + 7) != 0 )
  {
    result = *(_DWORD *)(a1 + 36);
    --*(_WORD *)(result + 198);
    *(_BYTE *)(a1 + 7) = 0;
  }
  return result;
}

