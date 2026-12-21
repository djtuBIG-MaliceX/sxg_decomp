// sub_3A775 @ 0x3a775 size 0x5c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3A775@<al>(int a1@<eax>, char a2)
{
  char *i; // esi
  int v3; // edi

  for ( i = *(char **)(a1 + 224); i != nullptr; i = *((char **)i + 10) )
  {
    if ( i[7] != 0 )
    {
      LOBYTE(a1) = i[133];
      if ( (_BYTE)a1 != 0 && (_BYTE)a1 == a2 )
      {
        LOBYTE(a1) = i[128];
        if ( (_BYTE)a1 != 0 )
        {
          v3 = (unsigned __int8)i[128];
          do
          {
            sub_37C4D((int)i);
            LOWORD(a1) = sub_3C8AC(i);
            i = (char *)&unk_D3A80 + 148 * (__int16)a1;
            --v3;
          }
          while ( v3 != 0 );
        }
        return a1;
      }
    }
  }
  return a1;
}

