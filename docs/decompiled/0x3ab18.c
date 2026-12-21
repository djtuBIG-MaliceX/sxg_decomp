// sub_3AB18 @ 0x3ab18 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_3AB18@<eax>(int a1@<eax>)
{
  int result; // eax
  unsigned __int8 v2; // cl

  *(_BYTE *)(a1 + 201) = 1;
  for ( result = *(_DWORD *)(a1 + 224); result != 0; result = *(_DWORD *)(result + 40) )
  {
    if ( *(_BYTE *)(result + 132) == 0x80
      && *(_BYTE *)(result + 8) == 0
      && *(_BYTE *)(result + 7) != 0
      && (*(_BYTE *)(result + 124) & 1) == 0 )
    {
      v2 = *(_BYTE *)(result + 105);
      if ( *(char *)(result + 107) > (int)v2 )
        *(_BYTE *)(result + 107) = v2;
    }
  }
  return result;
}

