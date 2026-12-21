// sub_35B96 @ 0x35b96 size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_35B96(int a1, int a2, int a3)
{
  int v3; // eax
  int result; // eax

  if ( byte_CF1E0 == 0 )
    return a3;
  v3 = *(_DWORD *)(a1 + 48);
  LOWORD(v3) = *(unsigned __int8 *)(v3 + 11);
  result = a3 + v3 - 64;
  if ( (__int16)result > 127 )
    return 127;
  if ( (result & 0x8000u) != 0 )
    return 0;
  return result;
}

