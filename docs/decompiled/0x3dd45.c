// sub_3DD45 @ 0x3dd45 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3DD45(int a1)
{
  char v1; // dl

  v1 = 0;
  if ( *(_BYTE *)(a1 + 351) != 0 )
  {
    if ( *(_BYTE *)(a1 + 351) == 1 || (v1 = 3, *(_BYTE *)(a1 + 351) != 2) )
      v1 = 2;
  }
  byte_CF267[288 * *(unsigned __int8 *)(a1 + 320)] = v1;
  sub_3CCB7(a1);
}

