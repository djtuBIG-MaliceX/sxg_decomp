// sub_34ED6 @ 0x34ed6 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34ED6(int a1)
{
  int result; // eax

  result = a1;
  *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
  --*(_WORD *)(a1 + 294);
  if ( (__int16)--*(_WORD *)(a1 + 296) <= 0 )
    *(_DWORD *)(a1 + 284) = *(_DWORD *)(a1 + 288);
  return result;
}

