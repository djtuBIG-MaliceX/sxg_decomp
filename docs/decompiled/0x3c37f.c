// sub_3C37F @ 0x3c37f size 0x15
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_3C37F@<ax>(char a1@<al>, char a2)
{
  char v2; // al

  v2 = a2 + a1;
  if ( (unsigned __int8)v2 > 0x7Fu )
    v2 = 127;
  return (unsigned __int8)(127 - v2);
}

