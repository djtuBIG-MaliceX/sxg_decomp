// sub_167E8 @ 0x167e8 size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_167E8@<eax>(int result@<eax>)
{
  int v1; // ecx
  int v2; // ecx

  v1 = *(_DWORD *)(result + 348);
  if ( *(char *)(result + 24) >= 0 )
  {
    *(_DWORD *)(result + 92) = v1;
    *(_DWORD *)(result + 96) = *(_DWORD *)(result + 352);
    v2 = *(_DWORD *)(result + 356);
  }
  else
  {
    *(_DWORD *)(result + 92) = 2 * v1;
    *(_DWORD *)(result + 96) = 2 * *(_DWORD *)(result + 352);
    v2 = 2 * *(_DWORD *)(result + 356);
  }
  *(_DWORD *)(result + 100) = v2;
  return result;
}

