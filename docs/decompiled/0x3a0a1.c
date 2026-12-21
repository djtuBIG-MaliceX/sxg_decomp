// sub_3A0A1 @ 0x3a0a1 size 0x92
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3A0A1@<al>(_BYTE *a1@<edi>)
{
  __int16 *v1; // ebx
  __int16 v2; // ax
  char *v3; // esi
  int i; // [esp+8h] [ebp-4h]

  v1 = (__int16 *)(a1 + 214);
  for ( i = 2; i != 0; --i )
  {
    v2 = *v1;
    if ( *v1 != -1 )
    {
      v3 = (char *)&unk_D3A80 + 148 * v2;
      if ( v3[8] != 0 )
      {
        LOBYTE(v2) = v3[125];
        if ( (_BYTE)v2 == a1[221] )
        {
          LOBYTE(v2) = v3[135];
          if ( a1[201] != 0 )
          {
            v3[134] = 1;
            if ( (v2 & 3) == 1 )
            {
              LOBYTE(v2) = v2 | 2;
              v3[135] = v2;
            }
            a1[218] |= 1u;
          }
          else
          {
            sub_37B76((int)v3);
            LOBYTE(v2) = sub_3952A((int)v3);
            v3[135] = 0;
            a1[218] &= ~2u;
          }
        }
      }
    }
    ++v1;
  }
  return v2;
}

