// sub_1966D @ 0x1966d size 0xb6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_1966D(int a1, float a2, __int16 a3)
{
  int v3; // eax

  if ( LOBYTE(a2) >= 0xFCu )
  {
    if ( a3 != -1 )
    {
      if ( (_BYTE)a1 != 0 )
      {
        if ( (unsigned __int8)a1 == 1 )
        {
          BYTE1(dword_CB909) = a3;
        }
        else if ( (unsigned __int8)a1 == 2 )
        {
          byte_CB908 = HIBYTE(a3);
          BYTE2(dword_CB909) = a3;
        }
        else
        {
          LOBYTE(v3) = a1 - 3;
          if ( (unsigned __int8)a1 != 3 )
            return v3;
        }
      }
      else
      {
        LOBYTE(dword_CB909) = a3;
      }
    }
    goto LABEL_20;
  }
  v3 = sub_1E6FA(a1, LODWORD(a2), a3);
  if ( v3 == 0 )
  {
    if ( (_BYTE)a1 == 0 )
    {
      word_CBB10[LOBYTE(a2)] = a3;
      goto LABEL_20;
    }
    if ( (unsigned __int8)a1 == 1 )
    {
      word_CBB30[LOBYTE(a2)] = a3;
      goto LABEL_20;
    }
    if ( (unsigned __int8)a1 == 2 )
    {
      *((_WORD *)&dword_CBB50 + LOBYTE(a2)) = a3;
      goto LABEL_20;
    }
    LOBYTE(v3) = a1 - 3;
    if ( (unsigned __int8)a1 == 3 )
    {
      *((_WORD *)&dword_CBB70 + LOBYTE(a2)) = a3;
LABEL_20:
      LOBYTE(v3) = sub_193A4(a1, a2);
    }
  }
  return v3;
}

