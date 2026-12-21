// sub_130E2 @ 0x130e2 size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_130E2(int a1)
{
  int result; // eax
  _DWORD *v2; // ecx

  if ( (*(_BYTE *)(a1 + 17) & 2) != 0 )
    return sub_12E9C((_DWORD *)a1, 513);
  result = sub_12908((_DWORD *)a1, 4u, 0);
  if ( result >= 0 )
  {
    if ( (*(_BYTE *)(a1 + 16) & 1) != 0 )
    {
      v2 = *(_DWORD **)(a1 + 32);
      *(_DWORD *)(a1 + 28) = 4;
      *v2 = 0;
    }
    else
    {
      *(_DWORD *)(a1 + 28) = 0;
      return -1073741811;
    }
  }
  return result;
}

