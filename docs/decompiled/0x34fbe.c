// sub_34FBE @ 0x34fbe size 0x36
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34FBE(int a1)
{
  int result; // eax
  unsigned __int8 v2; // cl
  int (__stdcall **v3)(int); // ecx

  result = a1;
  v2 = *(_BYTE *)(a1 + 313);
  *(_BYTE *)(a1 + 301) = v2;
  v3 = (int (__stdcall **)(int))dword_54B98[v2];
  *(_DWORD *)(a1 + 268) = v3;
  if ( v3 != nullptr )
    return (*v3)(a1);
  *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

