// sub_3D0C1 @ 0x3d0c1 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_3D0C1@<eax>(int a1@<eax>, unsigned __int8 a2@<cl>, unsigned __int8 a3)
{
  int v3; // eax
  unsigned __int16 v4; // cx
  unsigned __int16 v5; // ax
  int result; // eax

  v3 = *(_DWORD *)(a1 + 248);
  v4 = *(_WORD *)(v3 + 2 * a2);
  if ( v4 == 0xFFFF )
    v5 = 0;
  else
    v5 = *(unsigned __int8 *)(sub_39EBB(v4, v3) + 2);
  result = a3 * v5 / 64;
  if ( (unsigned __int16)result >= 0x80u )
    return 127;
  return result;
}

