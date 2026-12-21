// sub_3021E @ 0x3021e size 0x17
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3021E(int a1, int a2)
{
  int result; // eax

  result = sub_2FE98(a1, a2);
  if ( result != 0 )
    return *(_DWORD *)(result + 64);
  return result;
}

