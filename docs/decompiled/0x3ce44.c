// sub_3CE44 @ 0x3ce44 size 0x81
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3CE44@<al>(unsigned __int8 a1@<al>, unsigned __int8 a2@<cl>)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax
  int v5; // eax
  char v6; // al
  char v7; // al

  if ( a1 != 0 )
  {
    v2 = a1 - 1;
    if ( v2 != 0 )
    {
      v3 = v2 - 1;
      if ( v3 != 0 )
      {
        v4 = v3 - 1;
        if ( v4 != 0 )
        {
          v5 = v4 - 1;
          if ( v5 == 0 )
          {
            byte_CF1A2 = a2;
            LOBYTE(v5) = sub_383FC(34);
          }
        }
        else
        {
          if ( byte_CF194 == 65 )
            v6 = byte_51908[a2];
          else
            v6 = byte_51988[a2];
          byte_CF198 = v6;
          LOBYTE(v5) = sub_383FC(24);
        }
      }
      else
      {
        if ( byte_CF194 == 65 )
          v7 = byte_51808[a2];
        else
          v7 = byte_51888[a2];
        byte_CF197 = v7;
        LOBYTE(v5) = sub_383FC(23);
      }
    }
    else
    {
      byte_CF196 = byte_51A08[a2];
      LOBYTE(v5) = sub_383FC(22);
    }
  }
  else
  {
    LOBYTE(v5) = sub_3CE06(a2);
  }
  return v5;
}

