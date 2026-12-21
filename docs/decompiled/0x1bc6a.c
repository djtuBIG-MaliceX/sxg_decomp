// sub_1BC6A @ 0x1bc6a size 0x145
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1BC6A(unsigned __int8 *this, char a2)
{
  __int16 v2; // ax
  __int16 v3; // ax
  __int16 v4; // ax
  __int16 v5; // ax
  __int16 v7; // [esp+8h] [ebp+8h]
  __int16 v8; // [esp+8h] [ebp+8h]

  if ( a2 == 0 )
  {
    word_CB910[*this] = 927;
    word_CB910[*(this + 1)] = 1023;
    word_CB910[*(this + 2)] = 256;
    goto LABEL_22;
  }
  if ( this == (unsigned __int8 *)&unk_4820C )
  {
    v4 = (word_CB9EA >> 7) * (word_CB9F0 >> 7);
    if ( v4 >= 2 )
    {
      if ( v4 >= 4 )
      {
        if ( v4 >= 8 )
        {
          if ( v4 >= 16 )
            v5 = (dword_CB9FE & 0x380) + 512;
          else
            v5 = (dword_CB9FE & 0x380) + 384;
        }
        else
        {
          v5 = (dword_CB9FE & 0x380) + 256;
        }
      }
      else
      {
        v5 = (dword_CB9FE & 0x380) + 128;
      }
    }
    else
    {
      v5 = dword_CB9FE & 0x380;
    }
    if ( v5 >= 896 )
    {
      v7 = 895;
      goto LABEL_6;
    }
    v2 = dword_CB9FE & 0x7F | v5;
  }
  else
  {
    v2 = dword_CB9FE;
  }
  v7 = v2;
LABEL_6:
  word_CB910[*(this + 1)] = v7;
  word_CB910[*this] = v7;
  v8 = v7 >> 4;
  if ( v8 <= 10 )
    v3 = v8;
  else
    v3 = 10;
  word_CB910[*(this + 2)] = v3 + 245;
LABEL_22:
  word_CB910[*(this + 3)] = 960;
  return sub_1F243(4, this);
}

