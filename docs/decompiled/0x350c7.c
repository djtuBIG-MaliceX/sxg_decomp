// sub_350C7 @ 0x350c7 size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_350C7(int a1)
{
  int result; // eax
  unsigned __int8 v2; // cl
  int v3; // ecx

  result = a1;
  v2 = *(_BYTE *)(a1 + 313);
  *(_BYTE *)(a1 + 302) = v2;
  v3 = dword_50548[v2];
  *(_DWORD *)(a1 + 268) = v3;
  if ( v3 != 0 )
    *(_DWORD *)(a1 + 284) = sub_34F91;
  else
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

