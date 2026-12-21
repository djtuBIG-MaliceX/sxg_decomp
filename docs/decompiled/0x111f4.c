// sub_111F4 @ 0x111f4 size 0x78
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int64 __thiscall sub_111F4(__int64 *this, int a2)
{
  __int64 v2; // rax
  __int64 v3; // rax
  __int64 v4; // rax
  __int64 result; // rax
  __int64 v6; // rax
  __int64 v7; // rax

  v2 = *this;
  if ( a2 <= 0 )
  {
    v6 = v2 >> -(char)a2;
    *(_DWORD *)this = v6;
    LODWORD(v6) = *((_DWORD *)this + 2);
    *((_DWORD *)this + 1) = HIDWORD(v6);
    HIDWORD(v6) = *((_DWORD *)this + 3);
    v7 = v6 >> -(char)a2;
    *((_DWORD *)this + 2) = v7;
    LODWORD(v7) = *((_DWORD *)this + 4);
    *((_DWORD *)this + 3) = HIDWORD(v7);
    HIDWORD(v7) = *((_DWORD *)this + 5);
    result = v7 >> -(char)a2;
  }
  else
  {
    v3 = v2 << a2;
    *(_DWORD *)this = v3;
    LODWORD(v3) = *((_DWORD *)this + 2);
    *((_DWORD *)this + 1) = HIDWORD(v3);
    HIDWORD(v3) = *((_DWORD *)this + 3);
    v4 = v3 << a2;
    *((_DWORD *)this + 2) = v4;
    LODWORD(v4) = *((_DWORD *)this + 4);
    *((_DWORD *)this + 3) = HIDWORD(v4);
    HIDWORD(v4) = *((_DWORD *)this + 5);
    result = v4 << a2;
  }
  *(this + 2) = result;
  return result;
}

