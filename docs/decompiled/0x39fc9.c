// sub_39FC9 @ 0x39fc9 size 0x67
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __usercall sub_39FC9(_BYTE *a1@<edi>)
{
  __int16 *v1; // ebx
  int i; // ebp
  char *v3; // esi

  if ( a1[213] != 0 || (a1[218] & 1) != 0 )
  {
    v1 = (__int16 *)(a1 + 214);
    for ( i = 2; i != 0; --i )
    {
      if ( *v1 != -1 )
      {
        v3 = (char *)&unk_D3A80 + 148 * *v1;
        if ( v3[8] != 0 && v3[125] == a1[221] && v3[126] == a1[203] )
        {
          sub_37C4D((int)v3);
          sub_3952A((int)v3);
        }
      }
      ++v1;
    }
  }
}

