// sub_35F12 @ 0x35f12 size 0x62
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_35F12@<al>(__int16 a1@<ax>, int a2@<esi>, unsigned __int8 a3)
{
  unsigned __int8 v3; // cl
  char v4; // al
  char v5; // al

  if ( a3 != 64 )
  {
    v3 = byte_4F118[a3];
    if ( a3 <= 0x40u )
    {
      if ( (char)a1 >= (int)v3 )
        goto LABEL_7;
    }
    else if ( (char)a1 <= (int)v3 )
    {
      goto LABEL_7;
    }
    LOBYTE(a1) = byte_4F118[a3];
  }
LABEL_7:
  if ( (char)a1 >= 63 )
  {
    *(_WORD *)(a2 + 74) = 0x8000;
  }
  else
  {
    v4 = *(_BYTE *)(a2 + 91) + a1;
    if ( v4 < 0 )
      v4 = 0;
    if ( v4 < 63 )
    {
      v5 = *(_BYTE *)(a2 + 92) + v4;
      if ( v5 < 0 )
        v5 = 0;
      if ( v5 > 62 )
        v5 = 62;
    }
    else
    {
      v5 = 63;
    }
    a1 = word_4F098[v5];
    *(_WORD *)(a2 + 74) = a1;
  }
  return a1;
}

