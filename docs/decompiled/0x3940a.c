// sub_3940A @ 0x3940a size 0x7f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_3940A(int a1, __int16 a2, unsigned __int8 a3)
{
  __int16 v3; // si
  unsigned __int8 v4; // al
  char v5; // bl
  _BYTE *v6; // ecx
  signed __int8 v8; // [esp+13h] [ebp+Bh]

  v3 = -1;
  v4 = 0xFFu;
  v5 = -1;
  if ( word_CF326[144 * a3] != 0 )
    v4 = a3;
  v8 = 63;
  v6 = &unk_D3A04;
  do
  {
    LOBYTE(a2) = v6[2];
    if ( (_BYTE)a2 != 0 && (unsigned __int8)a2 > *(v6 - 196) )
    {
      if ( v5 == -1 )
        v5 = v8;
      a2 = (unsigned __int8)a2;
      if ( (unsigned __int8)a2 > (unsigned int)*(_WORD *)v6 )
        return sub_39274(v8, (unsigned __int8)a2);
    }
    v6 -= 288;
    --v8;
  }
  while ( v8 >= 0 );
  if ( v5 != -1 )
  {
    v4 = v5;
    return sub_39340(v4, a2);
  }
  if ( v4 != 0xFF )
    return sub_39340(v4, a2);
  return v3;
}

