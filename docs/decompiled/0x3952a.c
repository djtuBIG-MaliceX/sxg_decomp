// sub_3952A @ 0x3952a size 0x1b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3952A(int a1)
{
  int result; // eax

  if ( *(_BYTE *)(a1 + 8) != 0 )
  {
    result = *(_DWORD *)(a1 + 36);
    --*(_WORD *)(result + 196);
    *(_BYTE *)(a1 + 8) = 0;
  }
  return result;
}

