// sub_17E12 @ 0x17e12 size 0x67
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_17E12@<eax>(int a1@<edi>, int a2@<esi>, int a3, int a4)
{
  int v4; // ebx

  v4 = 1;
  if ( a1 != 0 )
  {
    sub_173B3(8, 0, 1);
    v4 = (*(int (__stdcall **)(int, int, int, _DWORD, int, int))((char *)&dword_6E104 + a2))(
           a3,
           a4,
           a1,
           *(int *)((char *)&dword_6E0EC + a2),
           dword_57470,
           dword_5747C);
    sub_173B3(8, a1, 0);
    sub_17BAA(&dword_57470, dword_57468, a1);
    sub_17BAA(&dword_5747C, dword_57474, a1);
  }
  return v4;
}

