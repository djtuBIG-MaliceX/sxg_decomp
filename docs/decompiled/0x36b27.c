// sub_36B27 @ 0x36b27 size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_36B27(int a1, _BYTE *a2)
{
  __int16 v2; // ax
  char *v3; // esi
  int v4; // ebx
  __int16 v5; // di

  LOBYTE(v2) = a1;
  v3 = *(char **)(a1 + 224);
  v4 = 0;
  while ( v3 != nullptr )
  {
    if ( v3[7] != 0 )
    {
      LOBYTE(v2) = v3[126];
      if ( (_BYTE)v2 == *a2 )
      {
        v5 = (unsigned __int8)v3[128];
        if ( v3[128] != 0 )
        {
          do
          {
            sub_37C4D(v3);
            v2 = sub_3C8AC(v3);
            if ( v2 == -1 )
              break;
            v3 = (char *)&unk_D3A80 + 148 * v2;
            ++v4;
          }
          while ( (__int16)v4 < v5 );
        }
        return v2;
      }
    }
    v3 = *((char **)v3 + 10);
  }
  return v2;
}

