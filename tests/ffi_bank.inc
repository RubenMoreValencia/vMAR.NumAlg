 { /* D01 */
  const int32_t req[5]={1,2,3,1,0};
  const double *a=NULL;
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={0,0,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_workspace_required(2,3,&nd)); expected[0]=(double)nd;
  if(!compare("D01",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D02 */
  const int32_t req[5]={2,3,1,1,0};
  const double a[]={0x1.1c37937e08000p+53,0x1.0000000000000p+0,-0x1.1c37937e08000p+53};
  const double b[]={0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.0000000000000p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={3,3,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_dot(V(a,3),V(b,3),expected));
  if(!compare("D02",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D03 */
  const int32_t req[5]={3,2,1,1,0};
  const double a[]={-0x1.8000000000000p+1,0x1.0000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,0,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_norm_l1(V(a,2),expected));
  if(!compare("D03",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D04 */
  const int32_t req[5]={4,2,1,1,0};
  const double a[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,0,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_norm_l2(V(a,2),expected));
  if(!compare("D04",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D05 */
  const int32_t req[5]={5,2,1,1,0};
  const double a[]={-0x1.8000000000000p+1,0x1.0000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,0,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_norm_linf(V(a,2),expected));
  if(!compare("D05",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D06 */
  const int32_t req[5]={6,2,1,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double b[]={0x1.0000000000000p+2,0x1.8000000000000p+2};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,2,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_distance_l2(V(a,2),V(b,2),expected));
  if(!compare("D06",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D07 */
  const int32_t req[5]={7,2,1,1,0};
  const double a[]={-0x0.0p+0,0x1.8000000000000p+1};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,0,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_copy_vec(V(a,2),VO(expected,2),W.real));
  if(!compare("D07",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D08 */
  const int32_t req[5]={8,2,1,1,0};
  const double a[]={0x1.8000000000000p+1,-0x1.0000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p+1};
  const int32_t sizes[7]={2,0,0,0,0,1,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_scale_vec(2,V(a,2),VO(expected,2),W.real));
  if(!compare("D08",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D09 */
  const int32_t req[5]={9,2,1,1,0};
  const double a[]={0x1.8000000000000p+1,-0x1.0000000000000p+2};
  const double b[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,2,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_add_vec(V(a,2),V(b,2),VO(expected,2),W.real));
  if(!compare("D09",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D10 */
  const int32_t req[5]={10,2,1,1,0};
  const double a[]={0x1.8000000000000p+1,-0x1.0000000000000p+2};
  const double b[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,2,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_sub_vec(V(a,2),V(b,2),VO(expected,2),W.real));
  if(!compare("D10",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D11 */
  const int32_t req[5]={11,2,1,1,0};
  const double a[]={0x1.8000000000000p+1,-0x1.0000000000000p+2};
  const double b[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p+1};
  const int32_t sizes[7]={2,2,0,0,0,1,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_axpy(2,V(a,2),V(b,2),VO(expected,2),W.real));
  if(!compare("D11",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D12 */
  const int32_t req[5]={12,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,0,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_norm_frobenius(M(a,2,3),expected));
  if(!compare("D12",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D13 */
  const int32_t req[5]={13,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,0,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_copy_mat(M(a,2,3),MO(expected,2,3),W.real));
  if(!compare("D13",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D14 */
  const int32_t req[5]={14,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,0,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_transpose(M(a,2,3),MO(expected,3,2),W.real));
  if(!compare("D14",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D15 */
  const int32_t req[5]={15,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p+1};
  const int32_t sizes[7]={6,0,0,0,0,1,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_scale_mat(2,M(a,2,3),MO(expected,2,3),W.real));
  if(!compare("D15",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D16 */
  const int32_t req[5]={16,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,6,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_add_mat(M(a,2,3),M(b,2,3),MO(expected,2,3),W.real));
  if(!compare("D16",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D17 */
  const int32_t req[5]={17,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+1};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,6,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_sub_mat(M(a,2,3),M(b,2,3),MO(expected,2,3),W.real));
  if(!compare("D17",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D18 */
  const int32_t req[5]={18,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={2,3,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_na_outer(V(a,2),V(b,3),MO(expected,2,3),W.real));
  if(!compare("D18",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D19 */
  const int32_t req[5]={19,2,3,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double b[]={0x1.0000000000000p+1,0x0.0p+0,-0x1.0000000000000p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,3,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_na_gemv(M(a,2,3),V(b,3),VO(expected,2),W.real));
  if(!compare("D19",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D20 */
  const int32_t req[5]={20,2,3,2,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.8000000000000p+1,0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double b[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x0.0p+0,0x1.0000000000000p+0,-0x1.0000000000000p+0,0x0.0p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,6,0,0,0,0,4};
  double expected[4]={0},actual[4]={0};
  GO(vmar_na_gemm(M(a,2,3),M(b,3,2),MO(expected,2,2),W.real));
  if(!compare("D20",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D21 */
  const int32_t req[5]={21,2,3,2,0};
  const double *a=NULL;
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={0,0,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nab_workspace_required(2,3,2,&nd,&ni));expected[0]=(double)nd;expected[1]=(double)ni;
  if(!compare("D21",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D22 */
  const int32_t req[5]={22,2,2,2,0};
  const double a[]={0x1.0000000000000p+1,NAN,0x1.0000000000000p+0,0x1.8000000000000p+1};
  const double b[]={0x1.0000000000000p+2,0x1.8000000000000p+2,0x1.0000000000000p+3,0x1.2000000000000p+3};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x0.0p+0,0x0.0p+0};
  const int32_t sizes[7]={4,4,0,0,0,3,4};
  double expected[4]={0},actual[4]={0};
  GO(vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,0,VMAR_NA_NO_TRANS,M(b,2,2),MO(expected,2,2),W));
  if(!compare("D22",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D23 */
  const int32_t req[5]={23,2,2,1,0};
  const double a[]={0x0.0p+0,0x1.0000000000000p+1,0x1.0000000000000p+0,0x1.8000000000000p+1};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,0,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nab_lu(M(a,2,2),MO(expected,2,2),PO(pr,2),W));expected[4]=(double)pr[0];expected[5]=(double)pr[1];
  if(!compare("D23",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D24 */
  const int32_t req[5]={24,2,2,2,0};
  const double a[]={0x1.0000000000000p+0,0x1.8000000000000p+1,0x0.0p+0,0x1.0000000000000p+1};
  const double b[]={0x1.0000000000000p+0,0x0.0p+0};
  const double c[]={0x1.0000000000000p+2,0x1.8000000000000p+2,0x1.c000000000000p+2,0x1.2000000000000p+3};
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,2,4,0,0,0,4};
  double expected[4]={0},actual[4]={0};
  pr[0]=1;pr[1]=0;GO(vmar_nab_lu_solve(M(a,2,2),P(pr,2),M(c,2,2),MO(expected,2,2),W));
  if(!compare("D24",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D25 */
  const int32_t req[5]={25,3,2,1,0};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.0000000000000p+1};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,0,0,0,0,0,10};
  double expected[10]={0},actual[10]={0};
  GO(vmar_nab_qrcp(M(a,3,2),MO(expected,3,2),VO(expected+6,2),PO(pr,2),W));expected[8]=(double)pr[0];expected[9]=(double)pr[1];
  if(!compare("D25",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D26 */
  const int32_t req[5]={26,3,2,1,0};
  const double a[]={0x1.0000000000000p+1,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x0.0p+0,0x0.0p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={6,2,0,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nab_qr_form_q(M(a,3,2),V(b,2),MO(expected,3,2),W));
  if(!compare("D26",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D27 */
  const int32_t req[5]={27,2,2,1,0};
  const double a[]={0x1.0000000000000p+1,0x0.0p+0,0x0.0p+0,0x1.cd2b297d889bcp-54};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={4,0,0,0,0,2,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nab_qr_rank(M(a,2,2),POL,&rk));putrank(expected,rk);
  if(!compare("D27",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D28 */
  const int32_t req[5]={28,2,2,1,0};
  const double a[]={0x1.0000000000000p+2,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.8000000000000p+1};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,0,0,0,0,0,4};
  double expected[4]={0},actual[4]={0};
  GO(vmar_nab_cholesky(M(a,2,2),MO(expected,2,2),W));
  if(!compare("D28",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D29 */
  const int32_t req[5]={29,2,2,1,0};
  const double a[]={0x1.0000000000000p+1,0x0.0p+0,0x1.0000000000000p+0,0x1.6a09e667f3bcdp+0};
  const double b[]={0x1.0000000000000p+3,0x1.0000000000000p+3};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,2,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nab_cholesky_solve(M(a,2,2),M(b,2,1),MO(expected,2,1),W));
  if(!compare("D29",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D30 */
  const int32_t req[5]={30,3,2,1,0};
  const double a[]={0x1.0000000000000p+1,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x0.0p+0,0x0.0p+0};
  const double c[]={0x0.0p+0,0x1.0000000000000p+0};
  const double d[]={0x1.0000000000000p+2,0x1.8000000000000p+1,0x1.4000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,2,3,0,2,2};
  double expected[2]={0},actual[2]={0};
  pr[0]=0;pr[1]=1;GO(vmar_nab_lstsq(M(a,3,2),V(b,2),P(pr,2),POL,M(d,3,1),MO(expected,2,1),W));
  if(!compare("D30",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D31 */
  const int32_t req[5]={31,3,2,2,0};
  const double a[]={0x1.0000000000000p+1,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x0.0p+0,0x0.0p+0};
  const double c[]={0x1.0000000000000p+2,0x1.0000000000000p+0,0x1.8000000000000p+1,0x1.0000000000000p+1,0x1.4000000000000p+2,0x1.8000000000000p+1};
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,6,0,0,2,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nab_project(M(a,3,2),V(b,2),POL,M(c,3,2),MO(expected,3,2),W));
  if(!compare("D31",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D32 */
  const int32_t req[5]={32,2,2,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.8000000000000p+1,0x0.0p+0,0x1.0000000000000p+1};
  const double b[]={0x1.0000000000000p+0,0x0.0p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,2,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  pr[0]=1;pr[1]=0;GO(vmar_nab_lu_logdet(M(a,2,2),P(pr,2),&det,W));expected[0]=det.sign;expected[1]=det.logabs;
  if(!compare("D32",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D33 */
  const int32_t req[5]={33,2,2,1,0};
  const double a[]={0x0.0p+0,0x1.0000000000000p+1,0x1.0000000000000p+0,0x1.8000000000000p+1};
  const double b[]={0x1.0000000000000p+0,0x1.8000000000000p+1,0x0.0p+0,0x1.0000000000000p+1};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0};
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={4,4,2,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  pr[0]=1;pr[1]=0;GO(vmar_nab_lu_rcond_inf(M(a,2,2),M(b,2,2),P(pr,2),expected,W));
  if(!compare("D33",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D34 */
  const int32_t req[5]={34,1,1,1,0};
  const double a[]={0x0.0000000000001p-1022};
  const double b[]={0x1.0000000000000p-1};
  const double c[]={0x0.0p+0};
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={1,1,1,0,0,0,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nab_solution_quality(M(a,1,1),V(b,1),V(c,1),&qual,W));putquality(expected,qual);
  if(!compare("D34",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D35 */
  const int32_t req[5]={35,2,2,1,0};
  const double a[]={0x1.0000000000000p+2,0x1.0000000000000p+0,0x1.0000000000000p+0,0x1.8000000000000p+1};
  const double b[]={0x1.0000000000000p+2,0x1.0000000000000p+0,0x1.0000000000000p-2,0x1.6000000000000p+1};
  const double c[]={0x0.0p+0,0x1.0000000000000p+0};
  const double d[]={0x1.8000000000000p+2,0x1.c000000000000p+2};
  const double e[]={0x0.0p+0,0x0.0p+0};
  const double params[]={0x0.0p+0,0x0.0p+0,0x1.0000000000000p+2};
  const int32_t sizes[7]={4,4,2,2,2,3,8};
  double expected[8]={0},actual[8]={0};
  pr[0]=0;pr[1]=1;GO(vmar_nab_lu_refine(M(a,2,2),M(b,2,2),P(pr,2),V(d,2),V(e,2),(vmar_na_refine_config){0,0,4},VO(expected,2),&qual,W));putquality(expected+2,qual);
  if(!compare("D35",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D36 */
  const int32_t req[5]={36,2,3,2,0};
  const double *a=NULL;
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={0,0,0,0,0,0,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nac_workspace_required(2,3,2,&nd,&ni));expected[0]=(double)nd;expected[1]=(double)ni;
  if(!compare("D36",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D37 */
  const int32_t req[5]={37,2,2,1,0};
  const double a[]={0x1.0000000000000p+2,0x1.8000000000000p+1,0x1.8000000000000p+1,0x1.4000000000000p+3};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p-50,0x1.9000000000000p+6};
  const int32_t sizes[7]={4,0,0,0,0,2,14};
  double expected[14]={0},actual[14]={0};
  GO(vmar_nac_eigh(M(a,2,2),CFG,VO(expected,2),MO(expected+2,2,2),&spec,W));putspec(expected+6,spec);
  if(!compare("D37",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D38 */
  const int32_t req[5]={38,3,2,1,0};
  const double a[]={0x1.0000000000000p+0,0x1.0000000000000p+1,0x1.0000000000000p+1,0x1.0000000000000p+2,0x1.8000000000000p+1,0x1.8000000000000p+2};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p-50,0x1.9000000000000p+6};
  const int32_t sizes[7]={6,0,0,0,0,2,20};
  double expected[20]={0},actual[20]={0};
  GO(vmar_nac_svd(M(a,3,2),CFG,MO(expected,3,2),VO(expected+6,2),MO(expected+8,2,2),&spec,W));putspec(expected+12,spec);
  if(!compare("D38",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D39 */
  const int32_t req[5]={39,2,1,1,0};
  const double a[]={0x1.0000000000001p+0,0x1.0000000000000p+0};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.ffffffffffffep-1};
  const int32_t sizes[7]={2,0,0,0,0,2,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nac_rank(V(a,2),(vmar_na_rank_policy){0,1-0x1p-52},&rk));putrank(expected,rk);
  if(!compare("D39",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D40 */
  const int32_t req[5]={40,3,2,1,0};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,4,0,0,2,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nac_pinv(M(a,3,2),V(b,2),M(c,2,2),POL,MO(expected,2,3),W));
  if(!compare("D40",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D41 */
  const int32_t req[5]={41,2,3,2,0};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0};
  const double d[]={0x1.0000000000000p+2,0x1.8000000000000p+2,0x1.8000000000000p+1,0x1.4000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={4,2,6,4,0,2,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nac_lstsq(M(a,2,2),V(b,2),M(c,2,3),POL,M(d,2,2),MO(expected,3,2),W));
  if(!compare("D41",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D42 */
  const int32_t req[5]={42,2,3,2,3};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0};
  const double d[]={0x1.0000000000000p+0,0x1.0000000000000p+2,0x1.0000000000000p+1,0x1.4000000000000p+2,0x1.8000000000000p+1,0x1.8000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={4,2,6,6,0,2,6};
  double expected[6]={0},actual[6]={0};
  GO(vmar_nac_project(M(a,2,2),V(b,2),M(c,2,3),POL,VMAR_NA_RIGHT_NULL,M(d,3,2),MO(expected,3,2),W));
  if(!compare("D42",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D43 */
  const int32_t req[5]={43,3,2,1,2};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,4,0,0,2,9};
  double expected[9]={0},actual[9]={0};
  GO(vmar_nac_basis(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_LEFT_NULL,MO(expected,3,3),W));
  if(!compare("D43",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D44 */
  const int32_t req[5]={44,1,1,1,0};
  const double a[]={0x1.0000000000000p+0};
  const double b[]={0x0.0000000000001p-1022};
  const double c[]={0x1.0000000000000p+0};
  const double d[]={0x0.0000000000001p-1022};
  const double *e=NULL;
  const double params[]={0x0.0000000000001p-1022};
  const int32_t sizes[7]={1,1,1,1,0,1,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_nac_tikhonov(M(a,1,1),V(b,1),M(c,1,1),DBL_TRUE_MIN,M(d,1,1),MO(expected,1,1),W));
  if(!compare("D44",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D45 */
  const int32_t req[5]={2,3,1,1,0};
  const double a[]={0x1.0000000000000p+600,-0x1.0000000000000p+600,0x1.0000000000000p+0};
  const double b[]={0x1.0000000000000p+600,0x1.0000000000000p+600,0x1.0000000000000p+0};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double *params=NULL;
  const int32_t sizes[7]={3,3,0,0,0,0,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_na_dot(V(a,3),V(b,3),expected));
  if(!compare("D45",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D46 */
  const int32_t req[5]={38,2,2,1,0};
  const double a[]={0x1.4e718d7d7625ap+664,0x0.0p+0,0x0.0p+0,0x1.87e92154ef7acp-665};
  const double *b=NULL;
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x1.0000000000000p-50,0x1.9000000000000p+6};
  const int32_t sizes[7]={4,0,0,0,0,2,18};
  double expected[18]={0},actual[18]={0};
  GO(vmar_nac_svd(M(a,2,2),CFG,MO(expected,2,2),VO(expected+4,2),MO(expected+6,2,2),&spec,W));putspec(expected+10,spec);
  if(!compare("D46",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D47 */
  const int32_t req[5]={42,3,2,1,0};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double d[]={0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,4,3,0,2,3};
  double expected[3]={0},actual[3]={0};
  GO(vmar_nac_project(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_COL,M(d,3,1),MO(expected,3,1),W));
  if(!compare("D47",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D48 */
  const int32_t req[5]={42,2,3,1,1};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0};
  const double d[]={0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={4,2,6,3,0,2,3};
  double expected[3]={0},actual[3]={0};
  GO(vmar_nac_project(M(a,2,2),V(b,2),M(c,2,3),POL,VMAR_NA_ROW,M(d,3,1),MO(expected,3,1),W));
  if(!compare("D48",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D49 */
  const int32_t req[5]={42,3,2,1,2};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0};
  const double b[]={0x1.0000000000000p+1,0x1.0000000000000p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double d[]={0x1.0000000000000p+2,0x1.4000000000000p+2,0x1.8000000000000p+2};
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.6849b86a12b9bp-47};
  const int32_t sizes[7]={6,2,4,3,0,2,3};
  double expected[3]={0},actual[3]={0};
  GO(vmar_nac_project(M(a,3,2),V(b,2),M(c,2,2),POL,VMAR_NA_LEFT_NULL,M(d,3,1),MO(expected,3,1),W));
  if(!compare("D49",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D50 */
  const int32_t req[5]={43,2,3,1,3};
  const double a[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0};
  const double b[]={0x0.0p+0,0x0.0p+0};
  const double c[]={0x1.0000000000000p+0,0x0.0p+0,0x0.0p+0,0x0.0p+0,0x1.0000000000000p+0,0x0.0p+0};
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x0.0p+0};
  const int32_t sizes[7]={4,2,6,0,0,2,9};
  double expected[9]={0},actual[9]={0};
  GO(vmar_nac_basis(M(a,2,2),V(b,2),M(c,2,3),(vmar_na_rank_policy){0,0},VMAR_NA_RIGHT_NULL,MO(expected,3,3),W));
  if(!compare("D50",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D51 */
  const int32_t req[5]={22,2,2,1,0};
  const double a[]={NAN,NAN,0x1.0000000000000p+1,NAN};
  const double b[]={0x1.8000000000000p+1,0x1.0000000000000p+2};
  const double *c=NULL;
  const double *d=NULL;
  const double *e=NULL;
  const double params[]={0x0.0p+0,0x1.0000000000000p+0,0x1.0000000000000p+0};
  const int32_t sizes[7]={4,2,0,0,0,3,2};
  double expected[2]={0},actual[2]={0};
  GO(vmar_nab_tri_solve(M(a,2,2),VMAR_NA_LOWER,1,VMAR_NA_TRANS,M(b,2,1),MO(expected,2,1),W));
  if(!compare("D51",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
 { /* D52 */
  const int32_t req[5]={44,1,1,1,0};
  const double a[]={0x1.0000000000000p+0};
  const double b[]={0x1.fffffffffffffp+1023};
  const double c[]={0x1.0000000000000p+0};
  const double d[]={0x1.fffffffffffffp+1023};
  const double *e=NULL;
  const double params[]={0x1.fffffffffffffp+1023};
  const int32_t sizes[7]={1,1,1,1,0,1,1};
  double expected[1]={0},actual[1]={0};
  GO(vmar_nac_tikhonov(M(a,1,1),V(b,1),M(c,1,1),DBL_MAX,M(d,1,1),MO(expected,1,1),W));
  if(!compare("D52",req,sizes,a,b,c,d,e,params,actual,expected,csv))return 1;
 }
