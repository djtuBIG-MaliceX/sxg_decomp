// sub_1BDAF @ 0x1bdaf size 0x99
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1BDAF(unsigned __int8 *this)
{
  __int16 v1; // dx
  __int16 v2; // ax

  v1 = dword_CB9FE;
  if ( this == (unsigned __int8 *)&unk_4820C )
  {
    if ( (unsigned __int16)((dword_CB9FE & 0x380) + 128) >= 0x380u )
      v2 = 895;
    else
      v2 = dword_CB9FE & 0x7F | ((dword_CB9FE & 0x380) + 128);
    word_CB910[*this] = dword_CB9FE;
    word_CB910[*(this + 1)] = v2;
  }
  else
  {
    word_CB910[*this] = dword_CB9FE & 0x380 | ((char)dword_CB9FE >> 1) & 0x3F;
    word_CB910[*(this + 1)] = v1;
  }
  word_CB910[*(this + 2)] = 256;
  word_CB910[*(this + 3)] = 960;
  return sub_1F243(4, this);
}

