// sub_32C77 @ 0x32c77 size 0x6e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_32C77(unsigned __int16 a1)
{
  int v1; // edi
  int i; // ebp
  __int16 *v3; // esi
  int v4; // [esp+4h] [ebp-4h]

  v4 = 0;
  if ( a1 != 0 )
  {
    do
    {
      word_F4520 = sub_3244E((unsigned __int16)word_F4520);
      v1 = 0;
      for ( i = 16; i != 0; --i )
      {
        v3 = (__int16 *)((char *)&unk_D3A80 + 148 * v1 + 148 * word_F4520);
        if ( *((_BYTE *)v3 + 2) != 0 && v3[8] == 0 )
          sub_327C3(v3);
        v1 += 32;
      }
      ++v4;
    }
    while ( (__int16)v4 < (int)a1 );
  }
}

