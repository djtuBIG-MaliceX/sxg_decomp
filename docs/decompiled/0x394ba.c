// sub_394BA @ 0x394ba size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_394BA(int a1, int a2)
{
  int result; // eax
  int v3; // esi

  result = a2;
  *(_DWORD *)(a2 + 36) = a1;
  v3 = *(_DWORD *)(a1 + 228);
  *(_DWORD *)(a1 + 228) = a2;
  *(_DWORD *)(a2 + 40) = 0;
  if ( v3 != 0 )
    *(_DWORD *)(v3 + 40) = a2;
  else
    *(_DWORD *)(a1 + 224) = a2;
  return result;
}

