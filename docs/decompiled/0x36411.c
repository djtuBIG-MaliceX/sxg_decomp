// sub_36411 @ 0x36411 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __thiscall sub_36411(_BYTE *this, char a2, char a3)
{
  char v3; // al
  char v4; // al
  char v5; // al

  v3 = a2 + ((char)(64 - a3) >> 2);
  if ( v3 <= 63 )
  {
    if ( v3 < 0 )
      v3 = 0;
  }
  else
  {
    v3 = 63;
  }
  v4 = *(this + 83) + v3;
  if ( v4 < 0 )
    v4 = 0;
  if ( v4 < 63 )
  {
    v5 = *(this + 84) + v4;
    if ( v5 > 62 )
      v5 = 62;
  }
  else
  {
    v5 = 63;
  }
  return word_4F298[v5];
}

