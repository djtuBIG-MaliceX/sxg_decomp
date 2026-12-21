// sub_35EAB @ 0x35eab size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_35EAB(int a1)
{
  int v1; // eax
  __int16 v2; // ax
  int v3; // edx

  if ( byte_CF1E0 == 1 )
    v1 = *(_DWORD *)(a1 + 52);
  else
    v1 = *(_DWORD *)(a1 + 48);
  v2 = sub_35BCE(a1, *(unsigned __int8 *)(v1 + 12));
  return sub_35C0A(v3, v2);
}

