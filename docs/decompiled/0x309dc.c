// sub_309DC @ 0x309dc size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_309DC(int a1)
{
  char *v1; // esi
  int i; // ebp
  char v3; // al

  v1 = (char *)&unk_CF262;
  for ( i = 64; i != 0; --i )
  {
    if ( v1[1] == (_BYTE)a1 )
    {
      v3 = *(v1 - 1);
      if ( v3 == BYTE2(a1) && *v1 == BYTE1(a1) )
      {
        sub_336B7(v3, v1 - 2);
        sub_33673(*v1, v1 - 2);
        sub_32293(v1 - 2, v1[1]);
      }
    }
    v1 += 288;
  }
}

