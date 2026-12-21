// sub_32BF5 @ 0x32bf5 size 0x82
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_32BF5(unsigned __int16 a1)
{
  int v1; // edi
  int i; // ebp
  char *v3; // esi
  int v5; // [esp+0h] [ebp-4h]

  sub_31832();
  v5 = 0;
  if ( a1 != 0 )
  {
    do
    {
      word_F4528 = sub_3244E((unsigned __int16)word_F4528);
      v1 = 0;
      for ( i = 16; i != 0; --i )
      {
        v3 = (char *)&unk_D3A80 + 148 * v1 + 148 * word_F4528;
        if ( v3[2] != 0 && (*((_WORD *)v3 + 7) & 1) != 0 )
        {
          *((_WORD *)v3 + 7) &= 0x3Eu;
          sub_328A7((unsigned __int16 *)v3);
        }
        v1 += 32;
      }
      ++v5;
    }
    while ( (__int16)v5 < (int)a1 );
  }
  return sub_31844();
}

