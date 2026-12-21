// sub_1BC23 @ 0x1bc23 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1BC23(unsigned __int8 *this, char a2)
{
  int v2; // eax

  if ( a2 == 127 )
  {
    LOWORD(v2) = 513;
  }
  else if ( a2 == -127 )
  {
    LOWORD(v2) = 511;
  }
  else
  {
    v2 = ((a2 << 9) / -127) & 0x3FF;
  }
  word_CB910[*this] = v2;
  return sub_1F243(1, this);
}

