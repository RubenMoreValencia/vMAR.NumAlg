#include "test_common.h"
int main(void){
{
double a[]={0x1.a57d224919a8dp-1022,0x1.a57d224919a8dp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R000_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.a57d224919a8dp-1022,0x1.a57d224919a8dp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R000_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.a57d224919a8dp-1022,0x1.a57d224919a8dp-1022,0x1p+0};
double o=77;
TEST("R000_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.a57d224919a8dp-1022,0x1.a57d224919a8dp-1022,0x1p+0};
double o=77;
TEST("R000_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.d10a6fc945a70p+1023,-0x1.40732a60e07d4p+0,0x0.cb6bbee412154p-1022,0x1.0746719d9d27fp-1022,0x1.83d02aa30b1dfp+1022,-0x0.d8391ac4d2b15p-1022,0x1.dced72943612ep+1023,0x1.5217c00ab9381p-855};
double b[]={-0x1.d4206dc51d9d8p+1022,0x1.dae96ed500b78p-1021,0x1.a0dac902ce455p+0,0x1.cb6ff27a34e86p+1022,0x1.f844ebbb7868ap+0,0x1.9dc8420ef6591p+0,0x1.0b0317adac021p+1023,-0x1.8f4b5dd78b0f0p-1021};
double o=77;
TEST("R001_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.d10a6fc945a70p+1023,-0x1.40732a60e07d4p+0,0x0.cb6bbee412154p-1022,0x1.0746719d9d27fp-1022,0x1.83d02aa30b1dfp+1022,-0x0.d8391ac4d2b15p-1022,0x1.dced72943612ep+1023,0x1.5217c00ab9381p-855};
double b[]={-0x1.d4206dc51d9d8p+1022,0x1.dae96ed500b78p-1021,0x1.a0dac902ce455p+0,0x1.cb6ff27a34e86p+1022,0x1.f844ebbb7868ap+0,0x1.9dc8420ef6591p+0,0x1.0b0317adac021p+1023,-0x1.8f4b5dd78b0f0p-1021};
double o=77;
TEST("R001_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.d10a6fc945a70p+1023,-0x1.40732a60e07d4p+0,0x0.cb6bbee412154p-1022,0x1.0746719d9d27fp-1022,0x1.83d02aa30b1dfp+1022,-0x0.d8391ac4d2b15p-1022,0x1.dced72943612ep+1023,0x1.5217c00ab9381p-855};
double o=77;
TEST("R001_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.d10a6fc945a70p+1023,-0x1.40732a60e07d4p+0,0x0.cb6bbee412154p-1022,0x1.0746719d9d27fp-1022,0x1.83d02aa30b1dfp+1022,-0x0.d8391ac4d2b15p-1022,0x1.dced72943612ep+1023,0x1.5217c00ab9381p-855};
double o=77;
TEST("R001_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.b35c625efad45p-1022,-0x0.980e120677920p-1022,-0x1.e9e6b84ab4b53p-1};
double b[]={0x1.47d059f67dce2p+1022,-0x1.bb1adc96fb50cp+1022,-0x1.9746a7304d389p-1021};
double o=77;
TEST("R002_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ecdd4963db42cp+0)));
}
{
double a[]={0x0.b35c625efad45p-1022,-0x0.980e120677920p-1022,-0x1.e9e6b84ab4b53p-1};
double b[]={0x1.47d059f67dce2p+1022,-0x1.bb1adc96fb50cp+1022,-0x1.9746a7304d389p-1021};
double o=77;
TEST("R002_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1397909bbf950p+1023)));
}
{
double a[]={0x0.b35c625efad45p-1022,-0x0.980e120677920p-1022,-0x1.e9e6b84ab4b53p-1};
double o=77;
TEST("R002_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e9e6b84ab4b53p-1)));
}
{
double a[]={0x0.b35c625efad45p-1022,-0x0.980e120677920p-1022,-0x1.e9e6b84ab4b53p-1};
double o=77;
TEST("R002_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e9e6b84ab4b53p-1)));
}
{
double a[]={-0x0.09f362c0e8b25p-1022};
double b[]={0x1.4abc5af44caf0p-1022};
double o=77;
TEST("R003_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x0.0p+0)));
}
{
double a[]={-0x0.09f362c0e8b25p-1022};
double b[]={0x1.4abc5af44caf0p-1022};
double o=77;
TEST("R003_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.54afbdb535615p-1022)));
}
{
double a[]={-0x0.09f362c0e8b25p-1022};
double o=77;
TEST("R003_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.09f362c0e8b25p-1022)));
}
{
double a[]={-0x0.09f362c0e8b25p-1022};
double o=77;
TEST("R003_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.09f362c0e8b25p-1022)));
}
{
double a[]={-0x1.ba73bb3ac2b67p+1023,0x1.63232b34b3e42p+1023,-0x0.053e03d7351edp-1022,0x1.23bbe96db982cp-1022,-0x1.582e73ef59f2ep+1023};
double b[]={0x1.e9dd6d5b5ece3p-1021,0x1.af50cc3f2665ap+1022,-0x1.57d1951386defp+0,-0x1.4fbef13f6e527p+0,0x0.2646413df7cc0p-1022};
double o=77;
TEST("R004_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ba73bb3ac2b67p+1023,0x1.63232b34b3e42p+1023,-0x0.053e03d7351edp-1022,0x1.23bbe96db982cp-1022,-0x1.582e73ef59f2ep+1023};
double b[]={0x1.e9dd6d5b5ece3p-1021,0x1.af50cc3f2665ap+1022,-0x1.57d1951386defp+0,-0x1.4fbef13f6e527p+0,0x0.2646413df7cc0p-1022};
double o=77;
TEST("R004_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ba73bb3ac2b67p+1023,0x1.63232b34b3e42p+1023,-0x0.053e03d7351edp-1022,0x1.23bbe96db982cp-1022,-0x1.582e73ef59f2ep+1023};
double o=77;
TEST("R004_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ba73bb3ac2b67p+1023,0x1.63232b34b3e42p+1023,-0x0.053e03d7351edp-1022,0x1.23bbe96db982cp-1022,-0x1.582e73ef59f2ep+1023};
double o=77;
TEST("R004_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double b[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double o=77;
TEST("R005_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double b[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double o=77;
TEST("R005_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double o=77;
TEST("R005_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f15ceb277ace5p+1023)));
}
{
double a[]={0x1.71773a58d0320p-1022,-0x1.c29d011bddce3p-1022,-0x1.f15ceb277ace5p+1023,-0x1.7f60eac4d4784p+813,0x1.5a09bc88f42b5p-1022,0x1.5e03d5c4c95a9p+0};
double o=77;
TEST("R005_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f15ceb277ace5p+1023)));
}
{
double a[]={-0x1.dc301a63d2d39p+1023,-0x1.3ca9ff0867170p+1022,-0x1.08f4fe4159e21p-1,-0x1.f365de0f1812dp+607,-0x1.6a7861b6494cfp+1023,0x1.19376e8d266d2p+1023,0x0.2ac9df8d400aep-1022,-0x1.bd7a58e7e30f5p+1023};
double b[]={0x1.6e05317225a75p-1022,0x0.e82fc23645e5ep-1022,0x1.3b6bf1f8f6238p+1022,0x0.7fe57eca47a77p-1022,0x1.7a527bb29c1e4p-1,-0x1.0a3f3a19e9b0ap-1,-0x1.2e6d9b8a20ce4p+1022,-0x0.4ec76cc1e100bp-1022};
double o=77;
TEST("R006_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.efaf1714ca2a6p+1023)));
}
{
double a[]={-0x1.dc301a63d2d39p+1023,-0x1.3ca9ff0867170p+1022,-0x1.08f4fe4159e21p-1,-0x1.f365de0f1812dp+607,-0x1.6a7861b6494cfp+1023,0x1.19376e8d266d2p+1023,0x0.2ac9df8d400aep-1022,-0x1.bd7a58e7e30f5p+1023};
double b[]={0x1.6e05317225a75p-1022,0x0.e82fc23645e5ep-1022,0x1.3b6bf1f8f6238p+1022,0x0.7fe57eca47a77p-1022,0x1.7a527bb29c1e4p-1,-0x1.0a3f3a19e9b0ap-1,-0x1.2e6d9b8a20ce4p+1022,-0x0.4ec76cc1e100bp-1022};
double o=77;
TEST("R006_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.dc301a63d2d39p+1023,-0x1.3ca9ff0867170p+1022,-0x1.08f4fe4159e21p-1,-0x1.f365de0f1812dp+607,-0x1.6a7861b6494cfp+1023,0x1.19376e8d266d2p+1023,0x0.2ac9df8d400aep-1022,-0x1.bd7a58e7e30f5p+1023};
double o=77;
TEST("R006_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.dc301a63d2d39p+1023,-0x1.3ca9ff0867170p+1022,-0x1.08f4fe4159e21p-1,-0x1.f365de0f1812dp+607,-0x1.6a7861b6494cfp+1023,0x1.19376e8d266d2p+1023,0x0.2ac9df8d400aep-1022,-0x1.bd7a58e7e30f5p+1023};
double o=77;
TEST("R006_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.b77cfa62f8d30p-1022,0x1.b77cfa62f8d30p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R007_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.b77cfa62f8d30p-1022,0x1.b77cfa62f8d30p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R007_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.b77cfa62f8d30p-1022,0x1.b77cfa62f8d30p-1022,0x1p+0};
double o=77;
TEST("R007_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.b77cfa62f8d30p-1022,0x1.b77cfa62f8d30p-1022,0x1p+0};
double o=77;
TEST("R007_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x0.60588bc5781b9p-1022,0x1.a1392853ac8b6p+446,-0x1.5bae5deaa242ap+0,-0x1.8c1f7d8ada572p+856,-0x1.87cf3673fcd35p+1022,-0x1.3a357e66e18ecp-1021};
double b[]={0x1.15aab17f7cc1bp+1022,-0x1.3880e4b6c8b08p-1,0x1.1202261093637p-1021,0x1.adacdd21b403cp+0,0x1.d19e263664314p+775,0x1.ac15a1110d588p+1023};
double o=77;
TEST("R008_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.60588bc5781b9p-1022,0x1.a1392853ac8b6p+446,-0x1.5bae5deaa242ap+0,-0x1.8c1f7d8ada572p+856,-0x1.87cf3673fcd35p+1022,-0x1.3a357e66e18ecp-1021};
double b[]={0x1.15aab17f7cc1bp+1022,-0x1.3880e4b6c8b08p-1,0x1.1202261093637p-1021,0x1.adacdd21b403cp+0,0x1.d19e263664314p+775,0x1.ac15a1110d588p+1023};
double o=77;
TEST("R008_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ead35588637a3p+1023)));
}
{
double a[]={0x0.60588bc5781b9p-1022,0x1.a1392853ac8b6p+446,-0x1.5bae5deaa242ap+0,-0x1.8c1f7d8ada572p+856,-0x1.87cf3673fcd35p+1022,-0x1.3a357e66e18ecp-1021};
double o=77;
TEST("R008_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.87cf3673fcd35p+1022)));
}
{
double a[]={0x0.60588bc5781b9p-1022,0x1.a1392853ac8b6p+446,-0x1.5bae5deaa242ap+0,-0x1.8c1f7d8ada572p+856,-0x1.87cf3673fcd35p+1022,-0x1.3a357e66e18ecp-1021};
double o=77;
TEST("R008_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.87cf3673fcd35p+1022)));
}
{
double a[]={-0x1.4e6f621d5b7c3p+1023,0x1.65dd18acad868p+1022,0x1.c58e1bb956f02p-499};
double b[]={-0x1.f221bcc249d6ep+1022,-0x1.b095513ae0f83p+1023,0x1.337b968b77c80p+1022};
double o=77;
TEST("R009_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4e6f621d5b7c3p+1023,0x1.65dd18acad868p+1022,0x1.c58e1bb956f02p-499};
double b[]={-0x1.f221bcc249d6ep+1022,-0x1.b095513ae0f83p+1023,0x1.337b968b77c80p+1022};
double o=77;
TEST("R009_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4e6f621d5b7c3p+1023,0x1.65dd18acad868p+1022,0x1.c58e1bb956f02p-499};
double o=77;
TEST("R009_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7b4b179b1eadap+1023)));
}
{
double a[]={-0x1.4e6f621d5b7c3p+1023,0x1.65dd18acad868p+1022,0x1.c58e1bb956f02p-499};
double o=77;
TEST("R009_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double b[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double o=77;
TEST("R010_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.93969a66d1117p+0)));
}
{
double a[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double b[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double o=77;
TEST("R010_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double o=77;
TEST("R010_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.416e9ef194a55p+0)));
}
{
double a[]={-0x0.adcf4d51f5964p-1022,-0x1.8d0fc3d38a56ep-1022,0x1.416e9ef194a55p+0,0x0.bce2b2ec5fe5fp-1022,-0x1.92fdbf151a81dp-1021,-0x1.fb726a77f00e2p-1022,-0x1.659622a36123dp-1022,0x0.c84af54657ed9p-1022};
double o=77;
TEST("R010_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.416e9ef194a55p+0)));
}
{
double a[]={0x1.3851441de84efp+0,-0x1.b431e5ff867ffp-1021,-0x0.db2bc5c04913bp-1022,0x1.315d09e0d4e67p-1,-0x1.deb4ca12550f5p+1023,0x1.a285985a0363ep-1,0x1.2673ef9667f24p-1022};
double b[]={0x1.e4eece27cfcb7p+1023,0x1.66fc9be13a803p-1,0x1.c18725afebb3dp+1022,-0x1.72043749c2ba5p-1021,-0x1.acb642da5db82p+0,-0x1.2c6d6af387bbap+1022,-0x1.a89d6f209c02ep-1021};
double o=77;
TEST("R011_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.3851441de84efp+0,-0x1.b431e5ff867ffp-1021,-0x0.db2bc5c04913bp-1022,0x1.315d09e0d4e67p-1,-0x1.deb4ca12550f5p+1023,0x1.a285985a0363ep-1,0x1.2673ef9667f24p-1022};
double b[]={0x1.e4eece27cfcb7p+1023,0x1.66fc9be13a803p-1,0x1.c18725afebb3dp+1022,-0x1.72043749c2ba5p-1021,-0x1.acb642da5db82p+0,-0x1.2c6d6af387bbap+1022,-0x1.a89d6f209c02ep-1021};
double o=77;
TEST("R011_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.3851441de84efp+0,-0x1.b431e5ff867ffp-1021,-0x0.db2bc5c04913bp-1022,0x1.315d09e0d4e67p-1,-0x1.deb4ca12550f5p+1023,0x1.a285985a0363ep-1,0x1.2673ef9667f24p-1022};
double o=77;
TEST("R011_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.deb4ca12550f5p+1023)));
}
{
double a[]={0x1.3851441de84efp+0,-0x1.b431e5ff867ffp-1021,-0x0.db2bc5c04913bp-1022,0x1.315d09e0d4e67p-1,-0x1.deb4ca12550f5p+1023,0x1.a285985a0363ep-1,0x1.2673ef9667f24p-1022};
double o=77;
TEST("R011_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.deb4ca12550f5p+1023)));
}
{
double a[]={0x1.ceb2bedf16099p-1,-0x1.8ddc8507b5ce4p-1021,-0x1.754b597308649p-1};
double b[]={-0x1.b86d4a4c61dc1p-1,0x1.6429b5391f98ep-1,-0x1.43abf0fbf94a8p+1022};
double o=77;
TEST("R012_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d7f8ca96f3acfp+1021)));
}
{
double a[]={0x1.ceb2bedf16099p-1,-0x1.8ddc8507b5ce4p-1021,-0x1.754b597308649p-1};
double b[]={-0x1.b86d4a4c61dc1p-1,0x1.6429b5391f98ep-1,-0x1.43abf0fbf94a8p+1022};
double o=77;
TEST("R012_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43abf0fbf94a8p+1022)));
}
{
double a[]={0x1.ceb2bedf16099p-1,-0x1.8ddc8507b5ce4p-1021,-0x1.754b597308649p-1};
double o=77;
TEST("R012_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2940de0aa64edp+0)));
}
{
double a[]={0x1.ceb2bedf16099p-1,-0x1.8ddc8507b5ce4p-1021,-0x1.754b597308649p-1};
double o=77;
TEST("R012_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a1ff0c290f371p+0)));
}
{
double a[]={-0x1.7e1340133562dp+420,0x1.d2ee5de2390b2p+1023,-0x0.93cab9ec6e813p-1022,0x1.b28d57be6cdf4p-1021,0x1.ddb89bca349ebp+1023,0x1.3fdf33745f848p-286,0x1.85c801005ab2cp-1022};
double b[]={0x1.ae2333a17fb5bp+0,-0x1.b82ad78b7d51cp-691,-0x1.9e2048e7b999ap+0,-0x1.65a3a27e8e4c2p-1021,0x1.30a05a14913cfp-1,-0x1.4f21815ac12b6p+1023,0x1.1a9ea76f16164p-1};
double o=77;
TEST("R013_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1c3b3a3d628afp+1023)));
}
{
double a[]={-0x1.7e1340133562dp+420,0x1.d2ee5de2390b2p+1023,-0x0.93cab9ec6e813p-1022,0x1.b28d57be6cdf4p-1021,0x1.ddb89bca349ebp+1023,0x1.3fdf33745f848p-286,0x1.85c801005ab2cp-1022};
double b[]={0x1.ae2333a17fb5bp+0,-0x1.b82ad78b7d51cp-691,-0x1.9e2048e7b999ap+0,-0x1.65a3a27e8e4c2p-1021,0x1.30a05a14913cfp-1,-0x1.4f21815ac12b6p+1023,0x1.1a9ea76f16164p-1};
double o=77;
TEST("R013_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.7e1340133562dp+420,0x1.d2ee5de2390b2p+1023,-0x0.93cab9ec6e813p-1022,0x1.b28d57be6cdf4p-1021,0x1.ddb89bca349ebp+1023,0x1.3fdf33745f848p-286,0x1.85c801005ab2cp-1022};
double o=77;
TEST("R013_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.7e1340133562dp+420,0x1.d2ee5de2390b2p+1023,-0x0.93cab9ec6e813p-1022,0x1.b28d57be6cdf4p-1021,0x1.ddb89bca349ebp+1023,0x1.3fdf33745f848p-286,0x1.85c801005ab2cp-1022};
double o=77;
TEST("R013_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.9aef9299643b9p-1022,-0x1.9aef9299643b9p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R014_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9aef9299643b9p-1022,-0x1.9aef9299643b9p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R014_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x1.9aef9299643b9p-1022,-0x1.9aef9299643b9p-1022,0x1p+0};
double o=77;
TEST("R014_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9aef9299643b9p-1022,-0x1.9aef9299643b9p-1022,0x1p+0};
double o=77;
TEST("R014_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double b[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double o=77;
TEST("R015_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double b[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double o=77;
TEST("R015_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double o=77;
TEST("R015_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eb41d50fa27b0p+1023)));
}
{
double a[]={0x1.41f285e649f6dp+1023,-0x1.730ea8ff4eb51p+1023};
double o=77;
TEST("R015_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.5843555ef8b41p+1022,0x1.7bdb9b15d46a4p+1023,0x1.f232c88011d13p-1021,0x1.71588c4f89e8dp+1022,-0x1.e8b354d09d3d2p+0};
double b[]={-0x1.de4dca97fbf49p-1022,-0x1.f5eb6d35f3c7ep-1021,-0x1.4fdaca057bf44p-1022,-0x1.6e61e43a3b650p+1023,-0x1.2031fac1808c9p-1021};
double o=77;
TEST("R016_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.5843555ef8b41p+1022,0x1.7bdb9b15d46a4p+1023,0x1.f232c88011d13p-1021,0x1.71588c4f89e8dp+1022,-0x1.e8b354d09d3d2p+0};
double b[]={-0x1.de4dca97fbf49p-1022,-0x1.f5eb6d35f3c7ep-1021,-0x1.4fdaca057bf44p-1022,-0x1.6e61e43a3b650p+1023,-0x1.2031fac1808c9p-1021};
double o=77;
TEST("R016_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.5843555ef8b41p+1022,0x1.7bdb9b15d46a4p+1023,0x1.f232c88011d13p-1021,0x1.71588c4f89e8dp+1022,-0x1.e8b354d09d3d2p+0};
double o=77;
TEST("R016_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c8191270b4722p+1023)));
}
{
double a[]={-0x1.5843555ef8b41p+1022,0x1.7bdb9b15d46a4p+1023,0x1.f232c88011d13p-1021,0x1.71588c4f89e8dp+1022,-0x1.e8b354d09d3d2p+0};
double o=77;
TEST("R016_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4c4f6a1753046p-1};
double b[]={-0x0.aa8ff4af6df9dp-1022};
double o=77;
TEST("R017_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.6eb3cd3795291p-1022)));
}
{
double a[]={-0x1.4c4f6a1753046p-1};
double b[]={-0x0.aa8ff4af6df9dp-1022};
double o=77;
TEST("R017_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4c4f6a1753046p-1)));
}
{
double a[]={-0x1.4c4f6a1753046p-1};
double o=77;
TEST("R017_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4c4f6a1753046p-1)));
}
{
double a[]={-0x1.4c4f6a1753046p-1};
double o=77;
TEST("R017_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4c4f6a1753046p-1)));
}
{
double a[]={0x1.360f456d661dfp+0,0x1.f1e5bbdeedb5dp+1022,0x1.32191fd3e9aaep+19,-0x1.a68c2ba5d9895p+1022,-0x1.6c83f70724521p-1022,0x1.ccbbcf82e7e8dp-856,0x1.144bbaf9f05f3p-1021};
double b[]={-0x1.29bb2d05e1b82p+1022,-0x1.a763ffe8fe872p+850,-0x1.6d5e6df03314ap-1,-0x0.997d714f2b002p-1022,0x1.9d926bd20b9b0p+1022,0x1.61f5f9bfc58e2p-74,0x1.466a9506f209cp-1};
double o=77;
TEST("R018_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.360f456d661dfp+0,0x1.f1e5bbdeedb5dp+1022,0x1.32191fd3e9aaep+19,-0x1.a68c2ba5d9895p+1022,-0x1.6c83f70724521p-1022,0x1.ccbbcf82e7e8dp-856,0x1.144bbaf9f05f3p-1021};
double b[]={-0x1.29bb2d05e1b82p+1022,-0x1.a763ffe8fe872p+850,-0x1.6d5e6df03314ap-1,-0x0.997d714f2b002p-1022,0x1.9d926bd20b9b0p+1022,0x1.61f5f9bfc58e2p-74,0x1.466a9506f209cp-1};
double o=77;
TEST("R018_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9e2a7dea45d00p+1023)));
}
{
double a[]={0x1.360f456d661dfp+0,0x1.f1e5bbdeedb5dp+1022,0x1.32191fd3e9aaep+19,-0x1.a68c2ba5d9895p+1022,-0x1.6c83f70724521p-1022,0x1.ccbbcf82e7e8dp-856,0x1.144bbaf9f05f3p-1021};
double o=77;
TEST("R018_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4683d89aea72dp+1023)));
}
{
double a[]={0x1.360f456d661dfp+0,0x1.f1e5bbdeedb5dp+1022,0x1.32191fd3e9aaep+19,-0x1.a68c2ba5d9895p+1022,-0x1.6c83f70724521p-1022,0x1.ccbbcf82e7e8dp-856,0x1.144bbaf9f05f3p-1021};
double o=77;
TEST("R018_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cc38f3c2639f9p+1023)));
}
{
double a[]={0x1.04224fa7696fep+0,0x1.b034bb3bc8c1ap-998,0x1.db51cc27127e1p-1022,-0x1.99e0537a6d79bp-1,-0x1.b3300253d5fdep-1021,-0x0.95e09c21f6b94p-1022};
double b[]={0x1.e0a1bc91129cep+1023,0x1.1becc7b72b0aap-1021,0x1.4f33c60e4744fp-1,-0x1.1e19233b0accep+1023,0x1.d6404bdbc9a5cp+1022,0x1.228e6d900ad61p+0};
double o=77;
TEST("R019_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.04224fa7696fep+0,0x1.b034bb3bc8c1ap-998,0x1.db51cc27127e1p-1022,-0x1.99e0537a6d79bp-1,-0x1.b3300253d5fdep-1021,-0x0.95e09c21f6b94p-1022};
double b[]={0x1.e0a1bc91129cep+1023,0x1.1becc7b72b0aap-1021,0x1.4f33c60e4744fp-1,-0x1.1e19233b0accep+1023,0x1.d6404bdbc9a5cp+1022,0x1.228e6d900ad61p+0};
double o=77;
TEST("R019_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.04224fa7696fep+0,0x1.b034bb3bc8c1ap-998,0x1.db51cc27127e1p-1022,-0x1.99e0537a6d79bp-1,-0x1.b3300253d5fdep-1021,-0x0.95e09c21f6b94p-1022};
double o=77;
TEST("R019_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4b29e3e9b5ef7p+0)));
}
{
double a[]={0x1.04224fa7696fep+0,0x1.b034bb3bc8c1ap-998,0x1.db51cc27127e1p-1022,-0x1.99e0537a6d79bp-1,-0x1.b3300253d5fdep-1021,-0x0.95e09c21f6b94p-1022};
double o=77;
TEST("R019_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d1127964a02ccp+0)));
}
{
double a[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double b[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double o=77;
TEST("R020_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double b[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double o=77;
TEST("R020_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double o=77;
TEST("R020_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.af0bc4f46a933p+1023,-0x1.70e16cd914883p+0,0x0.ae92f0e26d603p-1022,-0x1.f7a8cec2f084dp-1,0x0.f51aa7df3bd70p-1022,0x1.145b38443f1c5p+1023,0x1.5efeb73fc62f7p-1022,-0x0.f9a3b0f1cb00bp-1022};
double o=77;
TEST("R020_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e1e5fd4d544cdp-1,-0x1.e1e5fd4d544cdp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R021_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.e1e5fd4d544cdp-1,-0x1.e1e5fd4d544cdp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R021_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f12d5403ebe4cp+0)));
}
{
double a[]={-0x1.e1e5fd4d544cdp-1,-0x1.e1e5fd4d544cdp-1,0x1p+0};
double o=77;
TEST("R021_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.aa33fa7f6e455p+0)));
}
{
double a[]={-0x1.e1e5fd4d544cdp-1,-0x1.e1e5fd4d544cdp-1,0x1p+0};
double o=77;
TEST("R021_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.70f2fea6aa266p+1)));
}
{
double a[]={-0x1.ae35d1e90936dp+0};
double b[]={-0x1.f83e16ab81c1ep-1};
double o=77;
TEST("R022_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a7b126323c503p+0)));
}
{
double a[]={-0x1.ae35d1e90936dp+0};
double b[]={-0x1.f83e16ab81c1ep-1};
double o=77;
TEST("R022_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.642d8d2690abcp-1)));
}
{
double a[]={-0x1.ae35d1e90936dp+0};
double o=77;
TEST("R022_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ae35d1e90936dp+0)));
}
{
double a[]={-0x1.ae35d1e90936dp+0};
double o=77;
TEST("R022_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ae35d1e90936dp+0)));
}
{
double a[]={-0x0.9daba6b682b5fp-1022,-0x1.a17624bb620d2p-1,-0x1.2ed47e7331c49p+0,-0x1.5971c26158193p-1021};
double b[]={-0x1.2981db5576b92p-1021,0x1.125644a453cb3p+1022,-0x1.046ffe9b70ee8p-1,-0x1.8de53fb683e20p-1};
double o=77;
TEST("R023_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.bf5d20f03ffafp+1021)));
}
{
double a[]={-0x0.9daba6b682b5fp-1022,-0x1.a17624bb620d2p-1,-0x1.2ed47e7331c49p+0,-0x1.5971c26158193p-1021};
double b[]={-0x1.2981db5576b92p-1021,0x1.125644a453cb3p+1022,-0x1.046ffe9b70ee8p-1,-0x1.8de53fb683e20p-1};
double o=77;
TEST("R023_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.125644a453cb3p+1022)));
}
{
double a[]={-0x0.9daba6b682b5fp-1022,-0x1.a17624bb620d2p-1,-0x1.2ed47e7331c49p+0,-0x1.5971c26158193p-1021};
double o=77;
TEST("R023_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fcc0255bcfd2p+0)));
}
{
double a[]={-0x0.9daba6b682b5fp-1022,-0x1.a17624bb620d2p-1,-0x1.2ed47e7331c49p+0,-0x1.5971c26158193p-1021};
double o=77;
TEST("R023_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ff8f90d0e2cb2p+0)));
}
{
double a[]={-0x1.8c2e1824bf2ecp-1,-0x1.d4bfd8dfef6f4p+1023,0x1.b9a4e935e28dcp-1022,0x1.6a3edf94849dap-1,0x1.dd7969b6e4438p+355,-0x1.78accb1d34281p+1022,0x1.fc1c42aaf3b09p+0};
double b[]={0x1.28adcc5b02e50p+0,-0x1.e0f5cd20df153p-1,0x1.06e0ef9566fb1p-1,-0x1.33fb895d595b6p+0,-0x1.f41b2e956c51cp-1021,0x1.95d57382af8acp+0,-0x1.b3b5a0a93d214p-11};
double o=77;
TEST("R024_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1b865ac82449cp+1022)));
}
{
double a[]={-0x1.8c2e1824bf2ecp-1,-0x1.d4bfd8dfef6f4p+1023,0x1.b9a4e935e28dcp-1022,0x1.6a3edf94849dap-1,0x1.dd7969b6e4438p+355,-0x1.78accb1d34281p+1022,0x1.fc1c42aaf3b09p+0};
double b[]={0x1.28adcc5b02e50p+0,-0x1.e0f5cd20df153p-1,0x1.06e0ef9566fb1p-1,-0x1.33fb895d595b6p+0,-0x1.f41b2e956c51cp-1021,0x1.95d57382af8acp+0,-0x1.b3b5a0a93d214p-11};
double o=77;
TEST("R024_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f92b9779965dep+1023)));
}
{
double a[]={-0x1.8c2e1824bf2ecp-1,-0x1.d4bfd8dfef6f4p+1023,0x1.b9a4e935e28dcp-1022,0x1.6a3edf94849dap-1,0x1.dd7969b6e4438p+355,-0x1.78accb1d34281p+1022,0x1.fc1c42aaf3b09p+0};
double o=77;
TEST("R024_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f92b9779965dep+1023)));
}
{
double a[]={-0x1.8c2e1824bf2ecp-1,-0x1.d4bfd8dfef6f4p+1023,0x1.b9a4e935e28dcp-1022,0x1.6a3edf94849dap-1,0x1.dd7969b6e4438p+355,-0x1.78accb1d34281p+1022,0x1.fc1c42aaf3b09p+0};
double o=77;
TEST("R024_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double b[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double o=77;
TEST("R025_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double b[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double o=77;
TEST("R025_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double o=77;
TEST("R025_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.28e8959e183bbp+1023,0x1.919b141f6ba1bp-1021,0x1.f69eb433ed88fp+1023,0x1.d1438a74eacdcp-1022,-0x1.8471e515b919fp+1022};
double o=77;
TEST("R025_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.5300e2476eb9fp+1022,-0x1.292e592c1c948p-315};
double b[]={-0x1.f732b791ef5d9p-1021,0x0.2bdefbe4bf917p-1022};
double o=77;
TEST("R026_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.4d2cf2eeb75efp+2)));
}
{
double a[]={0x1.5300e2476eb9fp+1022,-0x1.292e592c1c948p-315};
double b[]={-0x1.f732b791ef5d9p-1021,0x0.2bdefbe4bf917p-1022};
double o=77;
TEST("R026_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5300e2476eb9fp+1022)));
}
{
double a[]={0x1.5300e2476eb9fp+1022,-0x1.292e592c1c948p-315};
double o=77;
TEST("R026_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5300e2476eb9fp+1022)));
}
{
double a[]={0x1.5300e2476eb9fp+1022,-0x1.292e592c1c948p-315};
double o=77;
TEST("R026_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5300e2476eb9fp+1022)));
}
{
double a[]={-0x1.98ba6d580e200p-1021,0x1.148004955dbf8p+0,0x0.17adf8e1bfd02p-1022,-0x1.4b66227b0df42p+1022,-0x1.7edb19d2ed33ap+0,-0x1.4d1f2ec5c4166p+1023,0x1.333404a939947p+1023,-0x1.481312c2e3f23p-1021};
double b[]={-0x1.ae15df9950b94p+1023,-0x0.2edbc5f27254bp-1022,-0x1.372419cc22320p-1,-0x1.02fe95584fa37p+0,-0x1.93060d34b1d05p-1022,0x0.538ff9e382856p-1022,-0x1.23224b0786a2ep-1021,0x1.b54d7c16f2853p+1022};
double o=77;
TEST("R027_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4f467f6afe6d7p+1022)));
}
{
double a[]={-0x1.98ba6d580e200p-1021,0x1.148004955dbf8p+0,0x0.17adf8e1bfd02p-1022,-0x1.4b66227b0df42p+1022,-0x1.7edb19d2ed33ap+0,-0x1.4d1f2ec5c4166p+1023,0x1.333404a939947p+1023,-0x1.481312c2e3f23p-1021};
double b[]={-0x1.ae15df9950b94p+1023,-0x0.2edbc5f27254bp-1022,-0x1.372419cc22320p-1,-0x1.02fe95584fa37p+0,-0x1.93060d34b1d05p-1022,0x0.538ff9e382856p-1022,-0x1.23224b0786a2ep-1021,0x1.b54d7c16f2853p+1022};
double o=77;
TEST("R027_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.98ba6d580e200p-1021,0x1.148004955dbf8p+0,0x0.17adf8e1bfd02p-1022,-0x1.4b66227b0df42p+1022,-0x1.7edb19d2ed33ap+0,-0x1.4d1f2ec5c4166p+1023,0x1.333404a939947p+1023,-0x1.481312c2e3f23p-1021};
double o=77;
TEST("R027_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e27e693ce4401p+1023)));
}
{
double a[]={-0x1.98ba6d580e200p-1021,0x1.148004955dbf8p+0,0x0.17adf8e1bfd02p-1022,-0x1.4b66227b0df42p+1022,-0x1.7edb19d2ed33ap+0,-0x1.4d1f2ec5c4166p+1023,0x1.333404a939947p+1023,-0x1.481312c2e3f23p-1021};
double o=77;
TEST("R027_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e4849fb3f9562p+0,-0x1.e4849fb3f9562p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R028_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.e4849fb3f9562p+0,-0x1.e4849fb3f9562p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R028_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.837ce74f5959ap+1)));
}
{
double a[]={-0x1.e4849fb3f9562p+0,-0x1.e4849fb3f9562p+0,0x1p+0};
double o=77;
TEST("R028_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6dbc6f5fbfccdp+1)));
}
{
double a[]={-0x1.e4849fb3f9562p+0,-0x1.e4849fb3f9562p+0,0x1p+0};
double o=77;
TEST("R028_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.32424fd9fcab1p+2)));
}
{
double a[]={-0x1.1881b7d4d817ep-1021,0x1.9a50e3f70f769p-466,-0x1.f70486da71080p-1022,-0x1.526649694f2b8p+0,0x1.d0f0a7b6d084ep+1023,0x0.cefc3d884e441p-1022,-0x1.f2d4ada003f2ap+1023,0x1.acdb0e6d72fd8p-1};
double b[]={-0x1.9fbec6c6a883ap-1,-0x1.a2732acaab4a9p+1023,0x1.7d754e85be040p-1,0x1.fd8bf3e47c0c7p-1022,-0x1.d689dcd5c404bp-1022,-0x1.f5b33cc6c6925p+1023,-0x1.403ef2d8f7477p+0,-0x1.38629894a4504p-731};
double o=77;
TEST("R029_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.1881b7d4d817ep-1021,0x1.9a50e3f70f769p-466,-0x1.f70486da71080p-1022,-0x1.526649694f2b8p+0,0x1.d0f0a7b6d084ep+1023,0x0.cefc3d884e441p-1022,-0x1.f2d4ada003f2ap+1023,0x1.acdb0e6d72fd8p-1};
double b[]={-0x1.9fbec6c6a883ap-1,-0x1.a2732acaab4a9p+1023,0x1.7d754e85be040p-1,0x1.fd8bf3e47c0c7p-1022,-0x1.d689dcd5c404bp-1022,-0x1.f5b33cc6c6925p+1023,-0x1.403ef2d8f7477p+0,-0x1.38629894a4504p-731};
double o=77;
TEST("R029_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.1881b7d4d817ep-1021,0x1.9a50e3f70f769p-466,-0x1.f70486da71080p-1022,-0x1.526649694f2b8p+0,0x1.d0f0a7b6d084ep+1023,0x0.cefc3d884e441p-1022,-0x1.f2d4ada003f2ap+1023,0x1.acdb0e6d72fd8p-1};
double o=77;
TEST("R029_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.1881b7d4d817ep-1021,0x1.9a50e3f70f769p-466,-0x1.f70486da71080p-1022,-0x1.526649694f2b8p+0,0x1.d0f0a7b6d084ep+1023,0x0.cefc3d884e441p-1022,-0x1.f2d4ada003f2ap+1023,0x1.acdb0e6d72fd8p-1};
double o=77;
TEST("R029_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double b[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double o=77;
TEST("R030_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double b[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double o=77;
TEST("R030_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double o=77;
TEST("R030_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f6b054d00398bp+1023)));
}
{
double a[]={0x1.451b192129bb5p+0,-0x1.be37c8bf18ec1p+1022,0x1.524df2725fed7p-1021,-0x1.7d2b6503873e2p+1022,0x1.d55cc7af7229ep-1021,-0x1.493781b8b109ep+1023,0x1.e28b3cd643c7bp+1022,0x1.0ca207a4d764fp-1021};
double o=77;
TEST("R030_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c9acb406d5367p+0,-0x1.331f8a22fb70fp+1023};
double b[]={0x1.22febad515d95p-1022,-0x1.f6b776837d0dcp+579};
double o=77;
TEST("R031_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c9acb406d5367p+0,-0x1.331f8a22fb70fp+1023};
double b[]={0x1.22febad515d95p-1022,-0x1.f6b776837d0dcp+579};
double o=77;
TEST("R031_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.331f8a22fb70fp+1023)));
}
{
double a[]={-0x1.c9acb406d5367p+0,-0x1.331f8a22fb70fp+1023};
double o=77;
TEST("R031_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.331f8a22fb70fp+1023)));
}
{
double a[]={-0x1.c9acb406d5367p+0,-0x1.331f8a22fb70fp+1023};
double o=77;
TEST("R031_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.331f8a22fb70fp+1023)));
}
{
double a[]={-0x1.06d25c8f70f17p-1,-0x0.8c735c9c3b564p-1022};
double b[]={0x1.840a6e4ed1531p+50,-0x1.3dc699c2a2cbep-527};
double o=77;
TEST("R032_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.8e6189c0538d3p+49)));
}
{
double a[]={-0x1.06d25c8f70f17p-1,-0x0.8c735c9c3b564p-1022};
double b[]={0x1.840a6e4ed1531p+50,-0x1.3dc699c2a2cbep-527};
double o=77;
TEST("R032_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.840a6e4ed1533p+50)));
}
{
double a[]={-0x1.06d25c8f70f17p-1,-0x0.8c735c9c3b564p-1022};
double o=77;
TEST("R032_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.06d25c8f70f17p-1)));
}
{
double a[]={-0x1.06d25c8f70f17p-1,-0x0.8c735c9c3b564p-1022};
double o=77;
TEST("R032_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.06d25c8f70f17p-1)));
}
{
double a[]={0x1.afa80fd105aa2p-1022,-0x1.74ea47e3f795ep-253,0x0.127bdfa577ea3p-1022};
double b[]={0x1.ce557d680c6b2p+1022,-0x1.a09871947a999p+1022,-0x1.9f392c41b8d4bp+1022};
double o=77;
TEST("R033_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2f6d62b06ab99p+770)));
}
{
double a[]={0x1.afa80fd105aa2p-1022,-0x1.74ea47e3f795ep-253,0x0.127bdfa577ea3p-1022};
double b[]={0x1.ce557d680c6b2p+1022,-0x1.a09871947a999p+1022,-0x1.9f392c41b8d4bp+1022};
double o=77;
TEST("R033_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.76120acdd0020p+1023)));
}
{
double a[]={0x1.afa80fd105aa2p-1022,-0x1.74ea47e3f795ep-253,0x0.127bdfa577ea3p-1022};
double o=77;
TEST("R033_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.74ea47e3f795ep-253)));
}
{
double a[]={0x1.afa80fd105aa2p-1022,-0x1.74ea47e3f795ep-253,0x0.127bdfa577ea3p-1022};
double o=77;
TEST("R033_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.74ea47e3f795ep-253)));
}
{
double a[]={-0x1.d4af11ad09fcdp-899,-0x1.83cfdcd739051p+1023,0x1.8dfc5f52cd161p-1,0x1.f5d25844956d7p-1021,0x1.daf690054f4cdp-1,-0x1.0a7be4f27631ep+1023,-0x1.9a9da10e6591ep+1023,-0x1.560a7e336e112p+1023};
double b[]={0x1.30de4f37ef232p-1021,0x1.1b0468f12a7a5p-1022,0x1.bc83742c73738p+1022,-0x1.5ecdadbf98f0ap+0,0x1.e961436389d41p-1021,0x1.19be08c876fb3p-1,-0x1.8b67a228fed08p-1021,0x0.70b0c0d34a5f8p-1022};
double o=77;
TEST("R034_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a1f9cd1a88904p+1019)));
}
{
double a[]={-0x1.d4af11ad09fcdp-899,-0x1.83cfdcd739051p+1023,0x1.8dfc5f52cd161p-1,0x1.f5d25844956d7p-1021,0x1.daf690054f4cdp-1,-0x1.0a7be4f27631ep+1023,-0x1.9a9da10e6591ep+1023,-0x1.560a7e336e112p+1023};
double b[]={0x1.30de4f37ef232p-1021,0x1.1b0468f12a7a5p-1022,0x1.bc83742c73738p+1022,-0x1.5ecdadbf98f0ap+0,0x1.e961436389d41p-1021,0x1.19be08c876fb3p-1,-0x1.8b67a228fed08p-1021,0x0.70b0c0d34a5f8p-1022};
double o=77;
TEST("R034_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d4af11ad09fcdp-899,-0x1.83cfdcd739051p+1023,0x1.8dfc5f52cd161p-1,0x1.f5d25844956d7p-1021,0x1.daf690054f4cdp-1,-0x1.0a7be4f27631ep+1023,-0x1.9a9da10e6591ep+1023,-0x1.560a7e336e112p+1023};
double o=77;
TEST("R034_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d4af11ad09fcdp-899,-0x1.83cfdcd739051p+1023,0x1.8dfc5f52cd161p-1,0x1.f5d25844956d7p-1021,0x1.daf690054f4cdp-1,-0x1.0a7be4f27631ep+1023,-0x1.9a9da10e6591ep+1023,-0x1.560a7e336e112p+1023};
double o=77;
TEST("R034_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.023a782136858p-1021,0x1.023a782136858p-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R035_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.023a782136858p-1021,0x1.023a782136858p-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R035_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.023a782136858p-1021,0x1.023a782136858p-1021,0x1p+0};
double o=77;
TEST("R035_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.023a782136858p-1021,0x1.023a782136858p-1021,0x1p+0};
double o=77;
TEST("R035_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.2969057547374p+1023,0x1.65a0626d272a9p+1022,-0x1.5fdedd890568ep-1022,-0x1.fb6567fbec6c2p-1022,-0x0.cd0a5fa5af20cp-1022};
double b[]={-0x1.6b3648bc26fbdp-613,-0x1.f387edcfe747dp+0,-0x1.20f3c8d9d66c9p+1022,-0x1.7bc1258ba5403p-1022,-0x1.c5835b0d17d36p-1022};
double o=77;
TEST("R036_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.5ceac1d34ae72p+1023)));
}
{
double a[]={-0x1.2969057547374p+1023,0x1.65a0626d272a9p+1022,-0x1.5fdedd890568ep-1022,-0x1.fb6567fbec6c2p-1022,-0x0.cd0a5fa5af20cp-1022};
double b[]={-0x1.6b3648bc26fbdp-613,-0x1.f387edcfe747dp+0,-0x1.20f3c8d9d66c9p+1022,-0x1.7bc1258ba5403p-1022,-0x1.c5835b0d17d36p-1022};
double o=77;
TEST("R036_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.77e641561e5a2p+1023)));
}
{
double a[]={-0x1.2969057547374p+1023,0x1.65a0626d272a9p+1022,-0x1.5fdedd890568ep-1022,-0x1.fb6567fbec6c2p-1022,-0x0.cd0a5fa5af20cp-1022};
double o=77;
TEST("R036_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5b06a67bacf55p+1023)));
}
{
double a[]={-0x1.2969057547374p+1023,0x1.65a0626d272a9p+1022,-0x1.5fdedd890568ep-1022,-0x1.fb6567fbec6c2p-1022,-0x0.cd0a5fa5af20cp-1022};
double o=77;
TEST("R036_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.dc3936abdacc9p+1023)));
}
{
double a[]={0x1.38c5683d56525p-1,0x1.4d9ecc9f384c8p-25,0x0.a172a3dae4084p-1022,0x1.01a5ebeb56d7fp-1022,0x1.0af7fa18c39fdp+1023};
double b[]={0x1.db0f862568409p-1022,0x1.97ac8813d8fb3p-1021,0x1.93f788bc7626ep+1023,0x1.53d7932498df2p-1021,-0x1.fafc0da6e2efap+1023};
double o=77;
TEST("R037_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.38c5683d56525p-1,0x1.4d9ecc9f384c8p-25,0x0.a172a3dae4084p-1022,0x1.01a5ebeb56d7fp-1022,0x1.0af7fa18c39fdp+1023};
double b[]={0x1.db0f862568409p-1022,0x1.97ac8813d8fb3p-1021,0x1.93f788bc7626ep+1023,0x1.53d7932498df2p-1021,-0x1.fafc0da6e2efap+1023};
double o=77;
TEST("R037_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.38c5683d56525p-1,0x1.4d9ecc9f384c8p-25,0x0.a172a3dae4084p-1022,0x1.01a5ebeb56d7fp-1022,0x1.0af7fa18c39fdp+1023};
double o=77;
TEST("R037_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0af7fa18c39fdp+1023)));
}
{
double a[]={0x1.38c5683d56525p-1,0x1.4d9ecc9f384c8p-25,0x0.a172a3dae4084p-1022,0x1.01a5ebeb56d7fp-1022,0x1.0af7fa18c39fdp+1023};
double o=77;
TEST("R037_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0af7fa18c39fdp+1023)));
}
{
double a[]={0x1.51962b4e0a6a2p+381,0x1.2a7b1e9c6fdefp+745,-0x1.11663baaf5012p-1,-0x1.05b1471b9daddp-639,-0x1.84d6747d48aacp-1022,-0x1.65f510c646260p+0};
double b[]={-0x1.f14d056ea163fp-1021,-0x1.23cb268899bdfp+0,0x1.00818f05fdda8p+0,-0x1.a25f0a94c331dp+1023,0x1.272334b09f9edp+1022,-0x1.90306ef1965c9p-1021};
double o=77;
TEST("R038_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.5436d05aa46bap+745)));
}
{
double a[]={0x1.51962b4e0a6a2p+381,0x1.2a7b1e9c6fdefp+745,-0x1.11663baaf5012p-1,-0x1.05b1471b9daddp-639,-0x1.84d6747d48aacp-1022,-0x1.65f510c646260p+0};
double b[]={-0x1.f14d056ea163fp-1021,-0x1.23cb268899bdfp+0,0x1.00818f05fdda8p+0,-0x1.a25f0a94c331dp+1023,0x1.272334b09f9edp+1022,-0x1.90306ef1965c9p-1021};
double o=77;
TEST("R038_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bba247f4c559ep+1023)));
}
{
double a[]={0x1.51962b4e0a6a2p+381,0x1.2a7b1e9c6fdefp+745,-0x1.11663baaf5012p-1,-0x1.05b1471b9daddp-639,-0x1.84d6747d48aacp-1022,-0x1.65f510c646260p+0};
double o=77;
TEST("R038_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2a7b1e9c6fdefp+745)));
}
{
double a[]={0x1.51962b4e0a6a2p+381,0x1.2a7b1e9c6fdefp+745,-0x1.11663baaf5012p-1,-0x1.05b1471b9daddp-639,-0x1.84d6747d48aacp-1022,-0x1.65f510c646260p+0};
double o=77;
TEST("R038_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2a7b1e9c6fdefp+745)));
}
{
double a[]={-0x1.c3c15a6448270p+0,0x0.699de2ce85fc0p-1022};
double b[]={0x0.d5c2abf8af548p-1022,0x1.f60fa5063a292p+1023};
double o=77;
TEST("R039_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9e441e2d336e5p+0)));
}
{
double a[]={-0x1.c3c15a6448270p+0,0x0.699de2ce85fc0p-1022};
double b[]={0x0.d5c2abf8af548p-1022,0x1.f60fa5063a292p+1023};
double o=77;
TEST("R039_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f60fa5063a292p+1023)));
}
{
double a[]={-0x1.c3c15a6448270p+0,0x0.699de2ce85fc0p-1022};
double o=77;
TEST("R039_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c3c15a6448270p+0)));
}
{
double a[]={-0x1.c3c15a6448270p+0,0x0.699de2ce85fc0p-1022};
double o=77;
TEST("R039_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c3c15a6448270p+0)));
}
{
double a[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double b[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double o=77;
TEST("R040_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double b[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double o=77;
TEST("R040_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double o=77;
TEST("R040_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.71fbc7a84f71cp+1022)));
}
{
double a[]={0x1.71fbc7a84f71cp+1022,-0x1.3b0012390f86ep+568};
double o=77;
TEST("R040_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.71fbc7a84f71cp+1022)));
}
{
double a[]={0x1.8c7649ac6898ap-229,-0x1.9c928a29c277cp+0,0x1.da279bda3df8cp-1021,0x1.c1abeb8571ac9p-1,-0x1.fd37259ac282cp+1022};
double b[]={-0x1.6eda87cf7c558p-1021,0x1.1701583336aebp+0,0x0.024273d3cfcc0p-1022,-0x1.fd38bea5d0c97p-480,0x1.ba9d94ba23571p-1022};
double o=77;
TEST("R041_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.4c84223816f11p+2)));
}
{
double a[]={0x1.8c7649ac6898ap-229,-0x1.9c928a29c277cp+0,0x1.da279bda3df8cp-1021,0x1.c1abeb8571ac9p-1,-0x1.fd37259ac282cp+1022};
double b[]={-0x1.6eda87cf7c558p-1021,0x1.1701583336aebp+0,0x0.024273d3cfcc0p-1022,-0x1.fd38bea5d0c97p-480,0x1.ba9d94ba23571p-1022};
double o=77;
TEST("R041_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fd37259ac282cp+1022)));
}
{
double a[]={0x1.8c7649ac6898ap-229,-0x1.9c928a29c277cp+0,0x1.da279bda3df8cp-1021,0x1.c1abeb8571ac9p-1,-0x1.fd37259ac282cp+1022};
double o=77;
TEST("R041_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fd37259ac282cp+1022)));
}
{
double a[]={0x1.8c7649ac6898ap-229,-0x1.9c928a29c277cp+0,0x1.da279bda3df8cp-1021,0x1.c1abeb8571ac9p-1,-0x1.fd37259ac282cp+1022};
double o=77;
TEST("R041_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fd37259ac282cp+1022)));
}
{
double a[]={-0x1.935f72c19f50cp-1022,-0x1.935f72c19f50cp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R042_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.935f72c19f50cp-1022,-0x1.935f72c19f50cp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R042_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x1.935f72c19f50cp-1022,-0x1.935f72c19f50cp-1022,0x1p+0};
double o=77;
TEST("R042_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.935f72c19f50cp-1022,-0x1.935f72c19f50cp-1022,0x1p+0};
double o=77;
TEST("R042_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.76571e4b6287fp-1022,-0x1.3bb08ea72a2d4p+1022,0x1.b662d496fa107p+0,-0x1.4bbe919b5da44p+1022};
double b[]={0x1.aa5d3fcbe694bp-972,-0x1.c6cf44db48bfbp-1,0x0.280545405ae6fp-1022,0x1.7051d8b75f137p+480};
double o=77;
TEST("R043_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.76571e4b6287fp-1022,-0x1.3bb08ea72a2d4p+1022,0x1.b662d496fa107p+0,-0x1.4bbe919b5da44p+1022};
double b[]={0x1.aa5d3fcbe694bp-972,-0x1.c6cf44db48bfbp-1,0x0.280545405ae6fp-1022,0x1.7051d8b75f137p+480};
double o=77;
TEST("R043_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c9f21dc134184p+1022)));
}
{
double a[]={-0x1.76571e4b6287fp-1022,-0x1.3bb08ea72a2d4p+1022,0x1.b662d496fa107p+0,-0x1.4bbe919b5da44p+1022};
double o=77;
TEST("R043_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c9f21dc134184p+1022)));
}
{
double a[]={-0x1.76571e4b6287fp-1022,-0x1.3bb08ea72a2d4p+1022,0x1.b662d496fa107p+0,-0x1.4bbe919b5da44p+1022};
double o=77;
TEST("R043_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43b7902143e8cp+1023)));
}
{
double a[]={-0x0.7c94303b48e51p-1022,-0x1.f0c7747661248p-1022,-0x1.0a7c4824f13dcp-1022,0x1.96838a0626af3p+1023};
double b[]={0x1.2958300ee9bc4p-961,-0x1.82374c50e6c80p+1022,-0x1.339e0d13f3dd3p+886,0x1.e4579f7702294p-1021};
double o=77;
TEST("R044_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.de3cec01b258cp+3)));
}
{
double a[]={-0x0.7c94303b48e51p-1022,-0x1.f0c7747661248p-1022,-0x1.0a7c4824f13dcp-1022,0x1.96838a0626af3p+1023};
double b[]={0x1.2958300ee9bc4p-961,-0x1.82374c50e6c80p+1022,-0x1.339e0d13f3dd3p+886,0x1.e4579f7702294p-1021};
double o=77;
TEST("R044_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c20c91b79e9ccp+1023)));
}
{
double a[]={-0x0.7c94303b48e51p-1022,-0x1.f0c7747661248p-1022,-0x1.0a7c4824f13dcp-1022,0x1.96838a0626af3p+1023};
double o=77;
TEST("R044_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.96838a0626af3p+1023)));
}
{
double a[]={-0x0.7c94303b48e51p-1022,-0x1.f0c7747661248p-1022,-0x1.0a7c4824f13dcp-1022,0x1.96838a0626af3p+1023};
double o=77;
TEST("R044_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.96838a0626af3p+1023)));
}
{
double a[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double b[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double o=77;
TEST("R045_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.68b620f25a5f9p-620)));
}
{
double a[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double b[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double o=77;
TEST("R045_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double o=77;
TEST("R045_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2fe0e3dc02c38p-310)));
}
{
double a[]={-0x1.c86149cb2e154p-529,-0x1.2fe0e3dc02c38p-310,-0x1.1e6bf7b5c1cc7p-1022};
double o=77;
TEST("R045_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2fe0e3dc02c38p-310)));
}
{
double a[]={0x0.be7bd1785c9a0p-1022,-0x1.e76a36e3f94c3p+0};
double b[]={-0x1.9f081e5133ff7p-1,0x1.c630e4c677b01p+0};
double o=77;
TEST("R046_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.b061ba6b87e38p+1)));
}
{
double a[]={0x0.be7bd1785c9a0p-1022,-0x1.e76a36e3f94c3p+0};
double b[]={-0x1.9f081e5133ff7p-1,0x1.c630e4c677b01p+0};
double o=77;
TEST("R046_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e219c9eec6c7ep+1)));
}
{
double a[]={0x0.be7bd1785c9a0p-1022,-0x1.e76a36e3f94c3p+0};
double o=77;
TEST("R046_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e76a36e3f94c3p+0)));
}
{
double a[]={0x0.be7bd1785c9a0p-1022,-0x1.e76a36e3f94c3p+0};
double o=77;
TEST("R046_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e76a36e3f94c3p+0)));
}
{
double a[]={-0x1.1af2136296e6cp+0,-0x1.b41b4dcb8ff42p+0};
double b[]={-0x0.0f66ae7bf0a43p-1022,-0x1.a8fdb6f0c377fp+1022};
double o=77;
TEST("R047_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.69feb7bd4c3f3p+1023)));
}
{
double a[]={-0x1.1af2136296e6cp+0,-0x1.b41b4dcb8ff42p+0};
double b[]={-0x0.0f66ae7bf0a43p-1022,-0x1.a8fdb6f0c377fp+1022};
double o=77;
TEST("R047_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a8fdb6f0c377fp+1022)));
}
{
double a[]={-0x1.1af2136296e6cp+0,-0x1.b41b4dcb8ff42p+0};
double o=77;
TEST("R047_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.03ed31f7e8ca6p+1)));
}
{
double a[]={-0x1.1af2136296e6cp+0,-0x1.b41b4dcb8ff42p+0};
double o=77;
TEST("R047_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6786b097136d7p+1)));
}
{
double a[]={-0x1.5e8bdad9c6072p+1023,-0x1.92f4dc2358990p-1,-0x1.71cc495f2a7b4p+1023,-0x1.66618d912d725p+1022,0x1.42e4f8fa6c316p-1022};
double b[]={-0x1.54ce760600712p-1022,-0x1.f24ff53c7d463p+1023,0x0.08cf2d45e333dp-1022,-0x1.c5e765d6d9befp-1022,0x1.1f4ab2faa7ce0p+1023};
double o=77;
TEST("R048_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.882f17e81f41bp+1023)));
}
{
double a[]={-0x1.5e8bdad9c6072p+1023,-0x1.92f4dc2358990p-1,-0x1.71cc495f2a7b4p+1023,-0x1.66618d912d725p+1022,0x1.42e4f8fa6c316p-1022};
double b[]={-0x1.54ce760600712p-1022,-0x1.f24ff53c7d463p+1023,0x0.08cf2d45e333dp-1022,-0x1.c5e765d6d9befp-1022,0x1.1f4ab2faa7ce0p+1023};
double o=77;
TEST("R048_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.5e8bdad9c6072p+1023,-0x1.92f4dc2358990p-1,-0x1.71cc495f2a7b4p+1023,-0x1.66618d912d725p+1022,0x1.42e4f8fa6c316p-1022};
double o=77;
TEST("R048_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.5e8bdad9c6072p+1023,-0x1.92f4dc2358990p-1,-0x1.71cc495f2a7b4p+1023,-0x1.66618d912d725p+1022,0x1.42e4f8fa6c316p-1022};
double o=77;
TEST("R048_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f92e2d92b8a62p-1,0x1.f92e2d92b8a62p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R049_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.f92e2d92b8a62p-1,0x1.f92e2d92b8a62p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R049_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fc9a03e1c1427p+0)));
}
{
double a[]={0x1.f92e2d92b8a62p-1,0x1.f92e2d92b8a62p-1,0x1p+0};
double o=77;
TEST("R049_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b779fd10bee28p+0)));
}
{
double a[]={0x1.f92e2d92b8a62p-1,0x1.f92e2d92b8a62p-1,0x1p+0};
double o=77;
TEST("R049_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c9716c95c531p+1)));
}
{
double a[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double b[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double o=77;
TEST("R050_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e1802ff7fdbbfp-1)));
}
{
double a[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double b[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double o=77;
TEST("R050_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double o=77;
TEST("R050_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f084282f19f54p-1)));
}
{
double a[]={0x1.f084282f19f54p-1,-0x1.955fbce55d37ep-144,-0x0.dfa8c6c791873p-1022};
double o=77;
TEST("R050_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f084282f19f54p-1)));
}
{
double a[]={0x1.12951891dbcc2p+1023,0x1.a4a1c5c7202aep-1021,0x1.d30c65254e62bp+1023,-0x1.af7f529b04229p+1023,-0x0.7700b123d216fp-1022,-0x1.965eef13f885ap-1021};
double b[]={0x0.84986706b061dp-1022,0x1.1429441cfe9fap-1022,-0x1.708afe0ec2ec6p-1,-0x1.047fa2bc8839fp+1023,-0x1.afb0e103b48f9p-1,0x1.0ab840992141ep+231};
double o=77;
TEST("R051_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12951891dbcc2p+1023,0x1.a4a1c5c7202aep-1021,0x1.d30c65254e62bp+1023,-0x1.af7f529b04229p+1023,-0x0.7700b123d216fp-1022,-0x1.965eef13f885ap-1021};
double b[]={0x0.84986706b061dp-1022,0x1.1429441cfe9fap-1022,-0x1.708afe0ec2ec6p-1,-0x1.047fa2bc8839fp+1023,-0x1.afb0e103b48f9p-1,0x1.0ab840992141ep+231};
double o=77;
TEST("R051_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12951891dbcc2p+1023,0x1.a4a1c5c7202aep-1021,0x1.d30c65254e62bp+1023,-0x1.af7f529b04229p+1023,-0x0.7700b123d216fp-1022,-0x1.965eef13f885ap-1021};
double o=77;
TEST("R051_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12951891dbcc2p+1023,0x1.a4a1c5c7202aep-1021,0x1.d30c65254e62bp+1023,-0x1.af7f529b04229p+1023,-0x0.7700b123d216fp-1022,-0x1.965eef13f885ap-1021};
double o=77;
TEST("R051_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d5e7cf5391606p+1023,-0x1.a47a80aacc63fp-1,-0x1.43946e7e4f4b9p+488,0x1.0e220f2b4d11ap-1,0x1.b9b384f13c4f7p-1};
double b[]={0x1.eec436b43e855p-1021,-0x0.6308badc50126p-1022,0x1.f7599bfec30a8p+1023,0x1.9e0a5881f88e2p+1023,0x1.c4c1c32cbb127p+1022};
double o=77;
TEST("R052_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d5e7cf5391606p+1023,-0x1.a47a80aacc63fp-1,-0x1.43946e7e4f4b9p+488,0x1.0e220f2b4d11ap-1,0x1.b9b384f13c4f7p-1};
double b[]={0x1.eec436b43e855p-1021,-0x0.6308badc50126p-1022,0x1.f7599bfec30a8p+1023,0x1.9e0a5881f88e2p+1023,0x1.c4c1c32cbb127p+1022};
double o=77;
TEST("R052_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d5e7cf5391606p+1023,-0x1.a47a80aacc63fp-1,-0x1.43946e7e4f4b9p+488,0x1.0e220f2b4d11ap-1,0x1.b9b384f13c4f7p-1};
double o=77;
TEST("R052_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d5e7cf5391606p+1023)));
}
{
double a[]={-0x1.d5e7cf5391606p+1023,-0x1.a47a80aacc63fp-1,-0x1.43946e7e4f4b9p+488,0x1.0e220f2b4d11ap-1,0x1.b9b384f13c4f7p-1};
double o=77;
TEST("R052_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d5e7cf5391606p+1023)));
}
{
double a[]={0x1.7664d3da1b036p-1022};
double b[]={-0x1.011a1e595c042p+1023};
double o=77;
TEST("R053_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.78016b4df9b8ap+1)));
}
{
double a[]={0x1.7664d3da1b036p-1022};
double b[]={-0x1.011a1e595c042p+1023};
double o=77;
TEST("R053_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.011a1e595c042p+1023)));
}
{
double a[]={0x1.7664d3da1b036p-1022};
double o=77;
TEST("R053_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7664d3da1b036p-1022)));
}
{
double a[]={0x1.7664d3da1b036p-1022};
double o=77;
TEST("R053_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7664d3da1b036p-1022)));
}
{
double a[]={0x1.a0308b3d29869p-1022,0x1.5b89c46ac631bp-1};
double b[]={0x1.031cf130b8bd1p-1022,0x1.511f96cdca934p+201};
double o=77;
TEST("R054_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c9ab3df97140ep+200)));
}
{
double a[]={0x1.a0308b3d29869p-1022,0x1.5b89c46ac631bp-1};
double b[]={0x1.031cf130b8bd1p-1022,0x1.511f96cdca934p+201};
double o=77;
TEST("R054_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.511f96cdca934p+201)));
}
{
double a[]={0x1.a0308b3d29869p-1022,0x1.5b89c46ac631bp-1};
double o=77;
TEST("R054_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5b89c46ac631bp-1)));
}
{
double a[]={0x1.a0308b3d29869p-1022,0x1.5b89c46ac631bp-1};
double o=77;
TEST("R054_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5b89c46ac631bp-1)));
}
{
double a[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double b[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double o=77;
TEST("R055_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double b[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double o=77;
TEST("R055_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double o=77;
TEST("R055_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bf8162f0ddcd5p+1022)));
}
{
double a[]={0x0.8c72c04f9f0bap-1022,0x1.5ff773dc2b85ap+0,0x1.5368675d9bddcp-1,-0x1.bf8162f0ddcd5p+1022};
double o=77;
TEST("R055_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bf8162f0ddcd5p+1022)));
}
{
double a[]={-0x1.9986d4e84b942p-1021,-0x1.9986d4e84b942p-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R056_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9986d4e84b942p-1021,-0x1.9986d4e84b942p-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R056_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x1.9986d4e84b942p-1021,-0x1.9986d4e84b942p-1021,0x1p+0};
double o=77;
TEST("R056_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9986d4e84b942p-1021,-0x1.9986d4e84b942p-1021,0x1p+0};
double o=77;
TEST("R056_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.2b2cc8073798cp-1022};
double b[]={0x1.cc755d0130deep+519};
double o=77;
TEST("R057_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.0d0ecfca86139p-502)));
}
{
double a[]={-0x1.2b2cc8073798cp-1022};
double b[]={0x1.cc755d0130deep+519};
double o=77;
TEST("R057_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cc755d0130deep+519)));
}
{
double a[]={-0x1.2b2cc8073798cp-1022};
double o=77;
TEST("R057_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2b2cc8073798cp-1022)));
}
{
double a[]={-0x1.2b2cc8073798cp-1022};
double o=77;
TEST("R057_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2b2cc8073798cp-1022)));
}
{
double a[]={0x1.a3e7fd8525622p+1023,0x1.7878302e483fdp+851,0x0.88815ae519669p-1022,0x1.e301aee175e18p-1022,0x1.154e4bd4a85c0p-1021};
double b[]={-0x1.8b1674551edabp+0,-0x1.a5d7638757da1p+0,-0x1.6534590b6fe5bp-1021,0x0.f54c88871ecd2p-1022,-0x1.0945737bbebd5p-1};
double o=77;
TEST("R058_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.a3e7fd8525622p+1023,0x1.7878302e483fdp+851,0x0.88815ae519669p-1022,0x1.e301aee175e18p-1022,0x1.154e4bd4a85c0p-1021};
double b[]={-0x1.8b1674551edabp+0,-0x1.a5d7638757da1p+0,-0x1.6534590b6fe5bp-1021,0x0.f54c88871ecd2p-1022,-0x1.0945737bbebd5p-1};
double o=77;
TEST("R058_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a3e7fd8525622p+1023)));
}
{
double a[]={0x1.a3e7fd8525622p+1023,0x1.7878302e483fdp+851,0x0.88815ae519669p-1022,0x1.e301aee175e18p-1022,0x1.154e4bd4a85c0p-1021};
double o=77;
TEST("R058_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a3e7fd8525622p+1023)));
}
{
double a[]={0x1.a3e7fd8525622p+1023,0x1.7878302e483fdp+851,0x0.88815ae519669p-1022,0x1.e301aee175e18p-1022,0x1.154e4bd4a85c0p-1021};
double o=77;
TEST("R058_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a3e7fd8525622p+1023)));
}
{
double a[]={0x1.210da529f5c84p+1023,0x1.c7cf73d49b0eep+1023,-0x1.71804e1b3b097p+0,-0x1.84eb3fa4eedb4p+1022,-0x1.04cea140b7482p+1023,0x1.5c2753fe0a20ep+0};
double b[]={0x1.3856c8c6b39fcp-1,-0x1.34d4c9a93820dp-1,-0x1.a655810109746p-1022,-0x1.d0fc77636d270p-1,-0x1.cecee7021c84ep+1023,-0x1.4bbd4c57d0d6dp+0};
double o=77;
TEST("R059_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.210da529f5c84p+1023,0x1.c7cf73d49b0eep+1023,-0x1.71804e1b3b097p+0,-0x1.84eb3fa4eedb4p+1022,-0x1.04cea140b7482p+1023,0x1.5c2753fe0a20ep+0};
double b[]={0x1.3856c8c6b39fcp-1,-0x1.34d4c9a93820dp-1,-0x1.a655810109746p-1022,-0x1.d0fc77636d270p-1,-0x1.cecee7021c84ep+1023,-0x1.4bbd4c57d0d6dp+0};
double o=77;
TEST("R059_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.210da529f5c84p+1023,0x1.c7cf73d49b0eep+1023,-0x1.71804e1b3b097p+0,-0x1.84eb3fa4eedb4p+1022,-0x1.04cea140b7482p+1023,0x1.5c2753fe0a20ep+0};
double o=77;
TEST("R059_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.210da529f5c84p+1023,0x1.c7cf73d49b0eep+1023,-0x1.71804e1b3b097p+0,-0x1.84eb3fa4eedb4p+1022,-0x1.04cea140b7482p+1023,0x1.5c2753fe0a20ep+0};
double o=77;
TEST("R059_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.df0b6dba376cap-1021};
double b[]={0x1.df0b6dba376cap-1021};
double o=77;
TEST("R060_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.df0b6dba376cap-1021};
double b[]={0x1.df0b6dba376cap-1021};
double o=77;
TEST("R060_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.df0b6dba376cap-1021};
double o=77;
TEST("R060_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.df0b6dba376cap-1021)));
}
{
double a[]={0x1.df0b6dba376cap-1021};
double o=77;
TEST("R060_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.df0b6dba376cap-1021)));
}
{
double a[]={0x1.ee69e79c34164p-1021,0x1.70625f2be1cedp+1023,0x1.012853a096c42p+1023};
double b[]={0x1.6462754332358p+1022,-0x1.978e353d88a55p+1022,0x1.2dbf8353d0303p+1023};
double o=77;
TEST("R061_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.ee69e79c34164p-1021,0x1.70625f2be1cedp+1023,0x1.012853a096c42p+1023};
double b[]={0x1.6462754332358p+1022,-0x1.978e353d88a55p+1022,0x1.2dbf8353d0303p+1023};
double o=77;
TEST("R061_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.ee69e79c34164p-1021,0x1.70625f2be1cedp+1023,0x1.012853a096c42p+1023};
double o=77;
TEST("R061_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c1433f4a97015p+1023)));
}
{
double a[]={0x1.ee69e79c34164p-1021,0x1.70625f2be1cedp+1023,0x1.012853a096c42p+1023};
double o=77;
TEST("R061_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e286a889091eap+1022};
double b[]={-0x1.8beee9b636c89p-1021};
double o=77;
TEST("R062_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.75240be0116dep+2)));
}
{
double a[]={-0x1.e286a889091eap+1022};
double b[]={-0x1.8beee9b636c89p-1021};
double o=77;
TEST("R062_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e286a889091eap+1022)));
}
{
double a[]={-0x1.e286a889091eap+1022};
double o=77;
TEST("R062_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e286a889091eap+1022)));
}
{
double a[]={-0x1.e286a889091eap+1022};
double o=77;
TEST("R062_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e286a889091eap+1022)));
}
{
double a[]={0x0.1d050f46dc986p-1022,0x0.1d050f46dc986p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R063_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x0.1d050f46dc986p-1022,0x0.1d050f46dc986p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R063_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x0.1d050f46dc986p-1022,0x0.1d050f46dc986p-1022,0x1p+0};
double o=77;
TEST("R063_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x0.1d050f46dc986p-1022,0x0.1d050f46dc986p-1022,0x1p+0};
double o=77;
TEST("R063_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.0e49e89c41e32p+0,-0x1.cc2bc4ca18718p+1022,-0x1.dad879e5f7e48p-1,0x1.79c7753afd755p+1022,0x0.213dc5edba40ep-1022,0x1.2e317fecf030cp-1,-0x1.d55fbced03057p-1};
double b[]={-0x0.a44719c59112fp-1022,0x1.996f0da2971c1p-1022,-0x1.d157c3e2f7cd6p+1023,0x1.357073a7f2e72p-1,-0x1.467bd7e2572dap+809,-0x1.36891f6c26fe6p-1021,-0x1.81f73f560377cp+1023};
double o=77;
TEST("R064_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0e49e89c41e32p+0,-0x1.cc2bc4ca18718p+1022,-0x1.dad879e5f7e48p-1,0x1.79c7753afd755p+1022,0x0.213dc5edba40ep-1022,0x1.2e317fecf030cp-1,-0x1.d55fbced03057p-1};
double b[]={-0x0.a44719c59112fp-1022,0x1.996f0da2971c1p-1022,-0x1.d157c3e2f7cd6p+1023,0x1.357073a7f2e72p-1,-0x1.467bd7e2572dap+809,-0x1.36891f6c26fe6p-1021,-0x1.81f73f560377cp+1023};
double o=77;
TEST("R064_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0e49e89c41e32p+0,-0x1.cc2bc4ca18718p+1022,-0x1.dad879e5f7e48p-1,0x1.79c7753afd755p+1022,0x0.213dc5edba40ep-1022,0x1.2e317fecf030cp-1,-0x1.d55fbced03057p-1};
double o=77;
TEST("R064_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.29b052b45a4cfp+1023)));
}
{
double a[]={-0x1.0e49e89c41e32p+0,-0x1.cc2bc4ca18718p+1022,-0x1.dad879e5f7e48p-1,0x1.79c7753afd755p+1022,0x0.213dc5edba40ep-1022,0x1.2e317fecf030cp-1,-0x1.d55fbced03057p-1};
double o=77;
TEST("R064_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2f99d028af37p+1023)));
}
{
double a[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double b[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double o=77;
TEST("R065_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double b[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double o=77;
TEST("R065_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double o=77;
TEST("R065_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.69bafddc54affp+1022)));
}
{
double a[]={0x1.69bafddc54affp+1022,0x1.d0321a407704fp+263,-0x1.9a9661a5e5a2cp-43,0x1.4516c3653e61ep+532,0x1.2ccb935804401p+0};
double o=77;
TEST("R065_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.69bafddc54affp+1022)));
}
{
double a[]={-0x1.d7a9a70d0251fp-1022,0x1.18aa43c44b4c4p+1022,-0x1.953636f581a02p-1,0x1.a574e308eeb83p-1022,-0x1.ab755886a0581p-1022};
double b[]={-0x1.150d21d6b2125p-1,0x1.d5fff87de6779p-168,-0x1.ca24c8f1387f5p-1021,0x1.9272da84c3263p-1021,-0x1.aa1c626118636p+0};
double o=77;
TEST("R066_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.01a448178bf78p+855)));
}
{
double a[]={-0x1.d7a9a70d0251fp-1022,0x1.18aa43c44b4c4p+1022,-0x1.953636f581a02p-1,0x1.a574e308eeb83p-1022,-0x1.ab755886a0581p-1022};
double b[]={-0x1.150d21d6b2125p-1,0x1.d5fff87de6779p-168,-0x1.ca24c8f1387f5p-1021,0x1.9272da84c3263p-1021,-0x1.aa1c626118636p+0};
double o=77;
TEST("R066_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.18aa43c44b4c4p+1022)));
}
{
double a[]={-0x1.d7a9a70d0251fp-1022,0x1.18aa43c44b4c4p+1022,-0x1.953636f581a02p-1,0x1.a574e308eeb83p-1022,-0x1.ab755886a0581p-1022};
double o=77;
TEST("R066_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.18aa43c44b4c4p+1022)));
}
{
double a[]={-0x1.d7a9a70d0251fp-1022,0x1.18aa43c44b4c4p+1022,-0x1.953636f581a02p-1,0x1.a574e308eeb83p-1022,-0x1.ab755886a0581p-1022};
double o=77;
TEST("R066_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.18aa43c44b4c4p+1022)));
}
{
double a[]={-0x1.e8464e8be439fp+0,0x1.de9f5781656ccp-1021,-0x0.4e5594c784e47p-1022,-0x1.94a40e465b820p+0,0x1.350e8d6fd6d82p+1022,-0x1.aa761abd88f9bp+1022};
double b[]={0x1.41c2ef089287cp+1022,-0x0.5febcc9bdafabp-1022,-0x1.6079c69502479p+1022,-0x1.5ffd11760619bp+1023,0x1.10a03856a5ac5p+1022,0x1.7df3484259633p-1022};
double o=77;
TEST("R067_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e8464e8be439fp+0,0x1.de9f5781656ccp-1021,-0x0.4e5594c784e47p-1022,-0x1.94a40e465b820p+0,0x1.350e8d6fd6d82p+1022,-0x1.aa761abd88f9bp+1022};
double b[]={0x1.41c2ef089287cp+1022,-0x0.5febcc9bdafabp-1022,-0x1.6079c69502479p+1022,-0x1.5ffd11760619bp+1023,0x1.10a03856a5ac5p+1022,0x1.7df3484259633p-1022};
double o=77;
TEST("R067_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.dc1085d63245ep+1023)));
}
{
double a[]={-0x1.e8464e8be439fp+0,0x1.de9f5781656ccp-1021,-0x0.4e5594c784e47p-1022,-0x1.94a40e465b820p+0,0x1.350e8d6fd6d82p+1022,-0x1.aa761abd88f9bp+1022};
double o=77;
TEST("R067_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.075642db68bfep+1023)));
}
{
double a[]={-0x1.e8464e8be439fp+0,0x1.de9f5781656ccp-1021,-0x0.4e5594c784e47p-1022,-0x1.94a40e465b820p+0,0x1.350e8d6fd6d82p+1022,-0x1.aa761abd88f9bp+1022};
double o=77;
TEST("R067_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fc25416afe8fp+1023)));
}
{
double a[]={-0x1.29410633a4a58p+183,-0x1.848f938301f53p-211,0x1.a26432c0d74f0p+0,0x1.e00020d0d4c09p+1022};
double b[]={-0x0.1707644e3cb68p-1022,-0x1.e86beccddf9e0p+369,0x1.9811a8ba0c214p-1021,0x1.e901625567975p+1022};
double o=77;
TEST("R068_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.29410633a4a58p+183,-0x1.848f938301f53p-211,0x1.a26432c0d74f0p+0,0x1.e00020d0d4c09p+1022};
double b[]={-0x0.1707644e3cb68p-1022,-0x1.e86beccddf9e0p+369,0x1.9811a8ba0c214p-1021,0x1.e901625567975p+1022};
double o=77;
TEST("R068_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.202830925ad80p+1017)));
}
{
double a[]={-0x1.29410633a4a58p+183,-0x1.848f938301f53p-211,0x1.a26432c0d74f0p+0,0x1.e00020d0d4c09p+1022};
double o=77;
TEST("R068_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e00020d0d4c09p+1022)));
}
{
double a[]={-0x1.29410633a4a58p+183,-0x1.848f938301f53p-211,0x1.a26432c0d74f0p+0,0x1.e00020d0d4c09p+1022};
double o=77;
TEST("R068_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e00020d0d4c09p+1022)));
}
{
double a[]={0x1.4fad643af4179p+0,-0x0.0fdbecb383012p-1022};
double b[]={-0x1.778f6bbe99e83p+0,0x1.30c79d377dfe8p-1021};
double o=77;
TEST("R069_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.ec730cf4bde10p+0)));
}
{
double a[]={0x1.4fad643af4179p+0,-0x0.0fdbecb383012p-1022};
double b[]={-0x1.778f6bbe99e83p+0,0x1.30c79d377dfe8p-1021};
double o=77;
TEST("R069_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.639e67fcc6ffep+1)));
}
{
double a[]={0x1.4fad643af4179p+0,-0x0.0fdbecb383012p-1022};
double o=77;
TEST("R069_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4fad643af4179p+0)));
}
{
double a[]={0x1.4fad643af4179p+0,-0x0.0fdbecb383012p-1022};
double o=77;
TEST("R069_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4fad643af4179p+0)));
}
{
double a[]={0x1.41b57943190bdp-1,0x1.41b57943190bdp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R070_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.41b57943190bdp-1,0x1.41b57943190bdp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R070_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ab932d31539ddp+0)));
}
{
double a[]={0x1.41b57943190bdp-1,0x1.41b57943190bdp-1,0x1p+0};
double o=77;
TEST("R070_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5677cc17fdf5bp+0)));
}
{
double a[]={0x1.41b57943190bdp-1,0x1.41b57943190bdp-1,0x1p+0};
double o=77;
TEST("R070_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.20dabca18c85ep+1)));
}
{
double a[]={0x1.e5a69c7be8b58p+1023};
double b[]={0x1.7b561f1167808p-1022};
double o=77;
TEST("R071_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.67d0854a1a411p+2)));
}
{
double a[]={0x1.e5a69c7be8b58p+1023};
double b[]={0x1.7b561f1167808p-1022};
double o=77;
TEST("R071_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e5a69c7be8b58p+1023)));
}
{
double a[]={0x1.e5a69c7be8b58p+1023};
double o=77;
TEST("R071_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e5a69c7be8b58p+1023)));
}
{
double a[]={0x1.e5a69c7be8b58p+1023};
double o=77;
TEST("R071_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e5a69c7be8b58p+1023)));
}
{
double a[]={-0x1.9e543cb716793p-1021,0x1.d4e6c38389dd3p+0,-0x1.2f4c5ed250696p+0,-0x1.7c0ebb74c768dp+1022,0x1.cee2253984c79p-792,-0x1.b8be09bbd7ad9p-1021};
double b[]={0x0.ee9001092a691p-1022,0x1.6d9612e8c01ebp-1,-0x0.70bf71e819203p-1022,0x1.40c6d056ae386p+0,-0x0.972d05add3589p-1022,-0x1.676bc9a27ab6bp+1022};
double o=77;
TEST("R072_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.dc3993039d7cdp+1022)));
}
{
double a[]={-0x1.9e543cb716793p-1021,0x1.d4e6c38389dd3p+0,-0x1.2f4c5ed250696p+0,-0x1.7c0ebb74c768dp+1022,0x1.cee2253984c79p-792,-0x1.b8be09bbd7ad9p-1021};
double b[]={0x0.ee9001092a691p-1022,0x1.6d9612e8c01ebp-1,-0x0.70bf71e819203p-1022,0x1.40c6d056ae386p+0,-0x0.972d05add3589p-1022,-0x1.676bc9a27ab6bp+1022};
double o=77;
TEST("R072_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.058c04e54b70ap+1023)));
}
{
double a[]={-0x1.9e543cb716793p-1021,0x1.d4e6c38389dd3p+0,-0x1.2f4c5ed250696p+0,-0x1.7c0ebb74c768dp+1022,0x1.cee2253984c79p-792,-0x1.b8be09bbd7ad9p-1021};
double o=77;
TEST("R072_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c0ebb74c768dp+1022)));
}
{
double a[]={-0x1.9e543cb716793p-1021,0x1.d4e6c38389dd3p+0,-0x1.2f4c5ed250696p+0,-0x1.7c0ebb74c768dp+1022,0x1.cee2253984c79p-792,-0x1.b8be09bbd7ad9p-1021};
double o=77;
TEST("R072_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c0ebb74c768dp+1022)));
}
{
double a[]={-0x0.ee1e0268b614ap-1022,0x1.1d7dccae1f561p-1022,-0x1.4a7ca0b845526p+1022,-0x0.209c03ae46120p-1022,-0x1.31e9425a8f1cep+1023};
double b[]={0x0.a3d5bf0793c28p-1022,-0x1.d874ebe11c105p+0,0x1.423ff93226d33p-1,0x1.07824016441afp+1023,-0x1.33dc7c9c8fa2dp-1021};
double o=77;
TEST("R073_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.a00358874b547p+1021)));
}
{
double a[]={-0x0.ee1e0268b614ap-1022,0x1.1d7dccae1f561p-1022,-0x1.4a7ca0b845526p+1022,-0x0.209c03ae46120p-1022,-0x1.31e9425a8f1cep+1023};
double b[]={0x0.a3d5bf0793c28p-1022,-0x1.d874ebe11c105p+0,0x1.423ff93226d33p-1,0x1.07824016441afp+1023,-0x1.33dc7c9c8fa2dp-1021};
double o=77;
TEST("R073_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b442e3c7a8adbp+1023)));
}
{
double a[]={-0x0.ee1e0268b614ap-1022,0x1.1d7dccae1f561p-1022,-0x1.4a7ca0b845526p+1022,-0x0.209c03ae46120p-1022,-0x1.31e9425a8f1cep+1023};
double o=77;
TEST("R073_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5bb028a513f9dp+1023)));
}
{
double a[]={-0x0.ee1e0268b614ap-1022,0x1.1d7dccae1f561p-1022,-0x1.4a7ca0b845526p+1022,-0x0.209c03ae46120p-1022,-0x1.31e9425a8f1cep+1023};
double o=77;
TEST("R073_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d72792b6b1c61p+1023)));
}
{
double a[]={-0x1.467261e98aa0ap+0};
double b[]={-0x1.e7092f10612b0p+196};
double o=77;
TEST("R074_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3687a7264d7adp+197)));
}
{
double a[]={-0x1.467261e98aa0ap+0};
double b[]={-0x1.e7092f10612b0p+196};
double o=77;
TEST("R074_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e7092f10612b0p+196)));
}
{
double a[]={-0x1.467261e98aa0ap+0};
double o=77;
TEST("R074_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.467261e98aa0ap+0)));
}
{
double a[]={-0x1.467261e98aa0ap+0};
double o=77;
TEST("R074_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.467261e98aa0ap+0)));
}
{
double a[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double b[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double o=77;
TEST("R075_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double b[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double o=77;
TEST("R075_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double o=77;
TEST("R075_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.76a098dd469b8p+1023,0x0.a4454ef511937p-1022,-0x1.8492b364e14cap+162,0x1.acb40682fe5b5p+1023,-0x0.739de7197c097p-1022,-0x1.ea9f7738248f3p+0,-0x0.37fd7ba7c8509p-1022};
double o=77;
TEST("R075_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12a6e61e7139bp+1023,0x1.bedbd56191304p-1022,0x1.b7feb5dbd1971p-658,-0x1.025554484e15bp-361};
double b[]={-0x1.7a0fd423f9b41p+1023,0x1.a7ae41170dcaap-1,0x1.34caa7f890b1dp+0,0x1.d5f9516d96bb2p+0};
double o=77;
TEST("R076_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12a6e61e7139bp+1023,0x1.bedbd56191304p-1022,0x1.b7feb5dbd1971p-658,-0x1.025554484e15bp-361};
double b[]={-0x1.7a0fd423f9b41p+1023,0x1.a7ae41170dcaap-1,0x1.34caa7f890b1dp+0,0x1.d5f9516d96bb2p+0};
double o=77;
TEST("R076_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9da3b81621e98p+1021)));
}
{
double a[]={-0x1.12a6e61e7139bp+1023,0x1.bedbd56191304p-1022,0x1.b7feb5dbd1971p-658,-0x1.025554484e15bp-361};
double o=77;
TEST("R076_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.12a6e61e7139bp+1023)));
}
{
double a[]={-0x1.12a6e61e7139bp+1023,0x1.bedbd56191304p-1022,0x1.b7feb5dbd1971p-658,-0x1.025554484e15bp-361};
double o=77;
TEST("R076_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.12a6e61e7139bp+1023)));
}
{
double a[]={-0x1.034f2fcd6057dp+1023,-0x1.034f2fcd6057dp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R077_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.034f2fcd6057dp+1023,-0x1.034f2fcd6057dp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R077_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6eb800c38926bp+1023)));
}
{
double a[]={-0x1.034f2fcd6057dp+1023,-0x1.034f2fcd6057dp+1023,0x1p+0};
double o=77;
TEST("R077_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6eb800c38926bp+1023)));
}
{
double a[]={-0x1.034f2fcd6057dp+1023,-0x1.034f2fcd6057dp+1023,0x1p+0};
double o=77;
TEST("R077_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e55cb449c0929p+1022,0x0.2cd2549ba7115p-1022,-0x1.f96d817c475f2p+0,0x0.ddabc9d5d5663p-1022,0x0.d9757e2f03563p-1022,0x1.fceb998581bfdp-1022,0x1.75d4d80cfdc52p+1022,-0x1.9a286bc96a39ap-1021};
double b[]={-0x1.f9b19f4cea880p-1021,-0x0.fa80ab7fbed39p-1022,0x1.d7571c30ce3fbp+421,0x1.96dec4b27ba70p+0,-0x1.d095080f569b9p-1,0x1.93c82a4271d48p+1023,-0x1.61c10c875eda8p+1023,0x1.0a6736a85f65fp-1021};
double o=77;
TEST("R078_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e55cb449c0929p+1022,0x0.2cd2549ba7115p-1022,-0x1.f96d817c475f2p+0,0x0.ddabc9d5d5663p-1022,0x0.d9757e2f03563p-1022,0x1.fceb998581bfdp-1022,0x1.75d4d80cfdc52p+1022,-0x1.9a286bc96a39ap-1021};
double b[]={-0x1.f9b19f4cea880p-1021,-0x0.fa80ab7fbed39p-1022,0x1.d7571c30ce3fbp+421,0x1.96dec4b27ba70p+0,-0x1.d095080f569b9p-1,0x1.93c82a4271d48p+1023,-0x1.61c10c875eda8p+1023,0x1.0a6736a85f65fp-1021};
double o=77;
TEST("R078_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e55cb449c0929p+1022,0x0.2cd2549ba7115p-1022,-0x1.f96d817c475f2p+0,0x0.ddabc9d5d5663p-1022,0x0.d9757e2f03563p-1022,0x1.fceb998581bfdp-1022,0x1.75d4d80cfdc52p+1022,-0x1.9a286bc96a39ap-1021};
double o=77;
TEST("R078_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3251c4e41916ap+1023)));
}
{
double a[]={-0x1.e55cb449c0929p+1022,0x0.2cd2549ba7115p-1022,-0x1.f96d817c475f2p+0,0x0.ddabc9d5d5663p-1022,0x0.d9757e2f03563p-1022,0x1.fceb998581bfdp-1022,0x1.75d4d80cfdc52p+1022,-0x1.9a286bc96a39ap-1021};
double o=77;
TEST("R078_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ad98c62b5f2bep+1023)));
}
{
double a[]={-0x1.043ceca77abd5p-1022};
double b[]={-0x1.af26ce96d2f52p+1023};
double o=77;
TEST("R079_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b64a057b71159p+1)));
}
{
double a[]={-0x1.043ceca77abd5p-1022};
double b[]={-0x1.af26ce96d2f52p+1023};
double o=77;
TEST("R079_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.af26ce96d2f52p+1023)));
}
{
double a[]={-0x1.043ceca77abd5p-1022};
double o=77;
TEST("R079_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.043ceca77abd5p-1022)));
}
{
double a[]={-0x1.043ceca77abd5p-1022};
double o=77;
TEST("R079_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.043ceca77abd5p-1022)));
}
{
double a[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double b[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double o=77;
TEST("R080_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double b[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double o=77;
TEST("R080_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double o=77;
TEST("R080_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2565111d0135p+1023)));
}
{
double a[]={-0x1.00bba11da935bp-1022,-0x1.b9a0f276c3d98p-112,-0x1.e361191c492bcp-1022,-0x1.a2565111d0135p+1023,0x1.5853866e34d3bp-1022};
double o=77;
TEST("R080_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2565111d0135p+1023)));
}
{
double a[]={-0x1.8faa47422c81ap-1022,-0x1.f9d41fe8b9694p-10,0x1.ee20fc09697a2p-1021,0x1.4287b49e892edp+0,0x1.3a97e29f18558p+1023};
double b[]={-0x1.f5b12a36d60c7p-358,-0x1.0530bdc8316b9p+0,0x1.22d48bfd1a838p-1,0x0.8a529b0ffd4a8p-1022,-0x1.8ca692b8db82bp-1};
double o=77;
TEST("R081_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.e76fa558d6f83p+1022)));
}
{
double a[]={-0x1.8faa47422c81ap-1022,-0x1.f9d41fe8b9694p-10,0x1.ee20fc09697a2p-1021,0x1.4287b49e892edp+0,0x1.3a97e29f18558p+1023};
double b[]={-0x1.f5b12a36d60c7p-358,-0x1.0530bdc8316b9p+0,0x1.22d48bfd1a838p-1,0x0.8a529b0ffd4a8p-1022,-0x1.8ca692b8db82bp-1};
double o=77;
TEST("R081_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3a97e29f18558p+1023)));
}
{
double a[]={-0x1.8faa47422c81ap-1022,-0x1.f9d41fe8b9694p-10,0x1.ee20fc09697a2p-1021,0x1.4287b49e892edp+0,0x1.3a97e29f18558p+1023};
double o=77;
TEST("R081_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3a97e29f18558p+1023)));
}
{
double a[]={-0x1.8faa47422c81ap-1022,-0x1.f9d41fe8b9694p-10,0x1.ee20fc09697a2p-1021,0x1.4287b49e892edp+0,0x1.3a97e29f18558p+1023};
double o=77;
TEST("R081_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3a97e29f18558p+1023)));
}
{
double a[]={0x0.dcae1e43cd17bp-1022,-0x1.b7c1e205bb886p-397};
double b[]={0x1.37f330adc4790p-1021,-0x1.4da2dc1b101f7p-1022};
double o=77;
TEST("R082_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x0.dcae1e43cd17bp-1022,-0x1.b7c1e205bb886p-397};
double b[]={0x1.37f330adc4790p-1021,-0x1.4da2dc1b101f7p-1022};
double o=77;
TEST("R082_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b7c1e205bb886p-397)));
}
{
double a[]={0x0.dcae1e43cd17bp-1022,-0x1.b7c1e205bb886p-397};
double o=77;
TEST("R082_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b7c1e205bb886p-397)));
}
{
double a[]={0x0.dcae1e43cd17bp-1022,-0x1.b7c1e205bb886p-397};
double o=77;
TEST("R082_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b7c1e205bb886p-397)));
}
{
double a[]={0x1.6b424583d8857p+328};
double b[]={0x1.aebc17fac7cabp+0};
double o=77;
TEST("R083_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.319a1bbaa87d0p+329)));
}
{
double a[]={0x1.6b424583d8857p+328};
double b[]={0x1.aebc17fac7cabp+0};
double o=77;
TEST("R083_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6b424583d8857p+328)));
}
{
double a[]={0x1.6b424583d8857p+328};
double o=77;
TEST("R083_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6b424583d8857p+328)));
}
{
double a[]={0x1.6b424583d8857p+328};
double o=77;
TEST("R083_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6b424583d8857p+328)));
}
{
double a[]={-0x1.806ace0b739f4p-543,-0x1.806ace0b739f4p-543,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R084_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.806ace0b739f4p-543,-0x1.806ace0b739f4p-543,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R084_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x1.806ace0b739f4p-543,-0x1.806ace0b739f4p-543,0x1p+0};
double o=77;
TEST("R084_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.806ace0b739f4p-543,-0x1.806ace0b739f4p-543,0x1p+0};
double o=77;
TEST("R084_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double b[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double o=77;
TEST("R085_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b090a3eb61628p+0)));
}
{
double a[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double b[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double o=77;
TEST("R085_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double o=77;
TEST("R085_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4cc56a497e837p+0)));
}
{
double a[]={-0x1.298f2483b7a78p+0,-0x1.29f605415d03fp-1,0x0.2fbd33de7bab4p-1022};
double o=77;
TEST("R085_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.be8a272466298p+0)));
}
{
double a[]={-0x1.6e2a21d13e41dp+1022,0x1.f355fca58ddadp-1};
double b[]={0x0.a0f19b1861105p-1022,-0x1.43194e7b83fdep-1021};
double o=77;
TEST("R086_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.cc67d145fc4ddp-1)));
}
{
double a[]={-0x1.6e2a21d13e41dp+1022,0x1.f355fca58ddadp-1};
double b[]={0x0.a0f19b1861105p-1022,-0x1.43194e7b83fdep-1021};
double o=77;
TEST("R086_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6e2a21d13e41dp+1022)));
}
{
double a[]={-0x1.6e2a21d13e41dp+1022,0x1.f355fca58ddadp-1};
double o=77;
TEST("R086_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6e2a21d13e41dp+1022)));
}
{
double a[]={-0x1.6e2a21d13e41dp+1022,0x1.f355fca58ddadp-1};
double o=77;
TEST("R086_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6e2a21d13e41dp+1022)));
}
{
double a[]={0x1.3779d02615f5dp-1021,-0x1.215034d5513ecp+1023};
double b[]={-0x1.bebf38573c4bbp-1022,0x1.507b980c8ff1ap+0};
double o=77;
TEST("R087_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.7c44f2b72eee6p+1023)));
}
{
double a[]={0x1.3779d02615f5dp-1021,-0x1.215034d5513ecp+1023};
double b[]={-0x1.bebf38573c4bbp-1022,0x1.507b980c8ff1ap+0};
double o=77;
TEST("R087_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.215034d5513ecp+1023)));
}
{
double a[]={0x1.3779d02615f5dp-1021,-0x1.215034d5513ecp+1023};
double o=77;
TEST("R087_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.215034d5513ecp+1023)));
}
{
double a[]={0x1.3779d02615f5dp-1021,-0x1.215034d5513ecp+1023};
double o=77;
TEST("R087_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.215034d5513ecp+1023)));
}
{
double a[]={-0x1.824000996ae61p-1021,-0x1.c79a5f2889bc6p+967};
double b[]={-0x1.92f87e9a6a3f4p+0,0x1.a32c434ebdf0bp-1021};
double o=77;
TEST("R088_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.750038089f307p-53)));
}
{
double a[]={-0x1.824000996ae61p-1021,-0x1.c79a5f2889bc6p+967};
double b[]={-0x1.92f87e9a6a3f4p+0,0x1.a32c434ebdf0bp-1021};
double o=77;
TEST("R088_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c79a5f2889bc6p+967)));
}
{
double a[]={-0x1.824000996ae61p-1021,-0x1.c79a5f2889bc6p+967};
double o=77;
TEST("R088_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c79a5f2889bc6p+967)));
}
{
double a[]={-0x1.824000996ae61p-1021,-0x1.c79a5f2889bc6p+967};
double o=77;
TEST("R088_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c79a5f2889bc6p+967)));
}
{
double a[]={-0x1.fc4d0f0cc38bfp-927,0x1.3bf0462cf31a9p-1021,0x1.05acd24e07f80p-1,-0x1.8cfe4277d0902p-1022,-0x0.f56c34e676ddap-1022};
double b[]={-0x1.643e55a753445p+0,0x1.e4063353bee61p+1023,-0x1.a14a47e53c894p+0,0x1.e26e582af3930p-964,0x1.de2423c49b708p+0};
double o=77;
TEST("R089_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.10044ed33a3d9p+3)));
}
{
double a[]={-0x1.fc4d0f0cc38bfp-927,0x1.3bf0462cf31a9p-1021,0x1.05acd24e07f80p-1,-0x1.8cfe4277d0902p-1022,-0x0.f56c34e676ddap-1022};
double b[]={-0x1.643e55a753445p+0,0x1.e4063353bee61p+1023,-0x1.a14a47e53c894p+0,0x1.e26e582af3930p-964,0x1.de2423c49b708p+0};
double o=77;
TEST("R089_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e4063353bee61p+1023)));
}
{
double a[]={-0x1.fc4d0f0cc38bfp-927,0x1.3bf0462cf31a9p-1021,0x1.05acd24e07f80p-1,-0x1.8cfe4277d0902p-1022,-0x0.f56c34e676ddap-1022};
double o=77;
TEST("R089_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05acd24e07f80p-1)));
}
{
double a[]={-0x1.fc4d0f0cc38bfp-927,0x1.3bf0462cf31a9p-1021,0x1.05acd24e07f80p-1,-0x1.8cfe4277d0902p-1022,-0x0.f56c34e676ddap-1022};
double o=77;
TEST("R089_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05acd24e07f80p-1)));
}
{
double a[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double b[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double o=77;
TEST("R090_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double b[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double o=77;
TEST("R090_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double o=77;
TEST("R090_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e553d3edb7fa1p+974)));
}
{
double a[]={-0x0.a90318a97edd7p-1022,0x1.e553d3edb7fa1p+974};
double o=77;
TEST("R090_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e553d3edb7fa1p+974)));
}
{
double a[]={0x1.c93a817e6a51fp+823,0x1.c93a817e6a51fp+823,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R091_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.c93a817e6a51fp+823,0x1.c93a817e6a51fp+823,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R091_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.434f34d7c4ff8p+824)));
}
{
double a[]={0x1.c93a817e6a51fp+823,0x1.c93a817e6a51fp+823,0x1p+0};
double o=77;
TEST("R091_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.434f34d7c4ff8p+824)));
}
{
double a[]={0x1.c93a817e6a51fp+823,0x1.c93a817e6a51fp+823,0x1p+0};
double o=77;
TEST("R091_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c93a817e6a51fp+824)));
}
{
double a[]={-0x1.47448983dc67bp-1021,0x1.26e3a26c07da7p+1023,-0x1.1a35d2345c808p-1021,-0x1.9683ca1dd2720p-1021,-0x1.93de8490404a2p+1022,-0x1.c5c179f121b28p-1021,-0x1.529fe6974f134p-129};
double b[]={0x0.54aadccef7aeap-1022,-0x1.7cc34ce616223p-1,0x1.058289fe7b4a9p+1022,-0x1.3305628297a8dp-1021,0x1.77bc5bc5dc150p+1023,-0x1.fbbb5326b6f3bp-1,-0x0.7bfb606c46afbp-1022};
double o=77;
TEST("R092_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.47448983dc67bp-1021,0x1.26e3a26c07da7p+1023,-0x1.1a35d2345c808p-1021,-0x1.9683ca1dd2720p-1021,-0x1.93de8490404a2p+1022,-0x1.c5c179f121b28p-1021,-0x1.529fe6974f134p-129};
double b[]={0x0.54aadccef7aeap-1022,-0x1.7cc34ce616223p-1,0x1.058289fe7b4a9p+1022,-0x1.3305628297a8dp-1021,0x1.77bc5bc5dc150p+1023,-0x1.fbbb5326b6f3bp-1,-0x0.7bfb606c46afbp-1022};
double o=77;
TEST("R092_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.47448983dc67bp-1021,0x1.26e3a26c07da7p+1023,-0x1.1a35d2345c808p-1021,-0x1.9683ca1dd2720p-1021,-0x1.93de8490404a2p+1022,-0x1.c5c179f121b28p-1021,-0x1.529fe6974f134p-129};
double o=77;
TEST("R092_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6567483f4402cp+1023)));
}
{
double a[]={-0x1.47448983dc67bp-1021,0x1.26e3a26c07da7p+1023,-0x1.1a35d2345c808p-1021,-0x1.9683ca1dd2720p-1021,-0x1.93de8490404a2p+1022,-0x1.c5c179f121b28p-1021,-0x1.529fe6974f134p-129};
double o=77;
TEST("R092_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f0d2e4b427ff8p+1023)));
}
{
double a[]={-0x1.4cb52a0a27ff7p-1,-0x1.fe7132f066755p+1023,0x1.57a06c5f97e4cp+1023,0x1.dc10cfa45aff6p-1,0x1.a4928906c7d70p+1022};
double b[]={-0x1.b82e2c22a1232p-1021,-0x1.a03e025258c78p+1022,0x1.22aba905d22cfp+0,0x1.2fa70ff999633p+1023,-0x1.2c8fe10f92aa9p+655};
double o=77;
TEST("R093_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4cb52a0a27ff7p-1,-0x1.fe7132f066755p+1023,0x1.57a06c5f97e4cp+1023,0x1.dc10cfa45aff6p-1,0x1.a4928906c7d70p+1022};
double b[]={-0x1.b82e2c22a1232p-1021,-0x1.a03e025258c78p+1022,0x1.22aba905d22cfp+0,0x1.2fa70ff999633p+1023,-0x1.2c8fe10f92aa9p+655};
double o=77;
TEST("R093_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4cb52a0a27ff7p-1,-0x1.fe7132f066755p+1023,0x1.57a06c5f97e4cp+1023,0x1.dc10cfa45aff6p-1,0x1.a4928906c7d70p+1022};
double o=77;
TEST("R093_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4cb52a0a27ff7p-1,-0x1.fe7132f066755p+1023,0x1.57a06c5f97e4cp+1023,0x1.dc10cfa45aff6p-1,0x1.a4928906c7d70p+1022};
double o=77;
TEST("R093_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.533fd44396657p+1023,-0x1.e57437e4b1688p+1022,0x1.37188e260a595p-1021,0x1.db675e8d1a8a7p+1022,0x1.099e8473fc73bp+1023,-0x1.c3e4768817533p+1023,0x0.13028ec8321f5p-1022,-0x1.0e4ad8605b939p+1022};
double b[]={-0x1.09bf5102be8c3p-1021,0x1.0c2e788ce23f7p-1022,-0x1.afd8f7dcbce3ap+0,0x1.3a9485a086f86p-1022,0x1.f894dc866014fp-1022,0x0.20b6cc6a7d4c3p-1022,-0x1.73cb36012543fp+1022,0x0.9007971e3c314p-1022};
double o=77;
TEST("R094_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.228f74f46ca4cp+1)));
}
{
double a[]={0x1.533fd44396657p+1023,-0x1.e57437e4b1688p+1022,0x1.37188e260a595p-1021,0x1.db675e8d1a8a7p+1022,0x1.099e8473fc73bp+1023,-0x1.c3e4768817533p+1023,0x0.13028ec8321f5p-1022,-0x1.0e4ad8605b939p+1022};
double b[]={-0x1.09bf5102be8c3p-1021,0x1.0c2e788ce23f7p-1022,-0x1.afd8f7dcbce3ap+0,0x1.3a9485a086f86p-1022,0x1.f894dc866014fp-1022,0x0.20b6cc6a7d4c3p-1022,-0x1.73cb36012543fp+1022,0x0.9007971e3c314p-1022};
double o=77;
TEST("R094_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.533fd44396657p+1023,-0x1.e57437e4b1688p+1022,0x1.37188e260a595p-1021,0x1.db675e8d1a8a7p+1022,0x1.099e8473fc73bp+1023,-0x1.c3e4768817533p+1023,0x0.13028ec8321f5p-1022,-0x1.0e4ad8605b939p+1022};
double o=77;
TEST("R094_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.533fd44396657p+1023,-0x1.e57437e4b1688p+1022,0x1.37188e260a595p-1021,0x1.db675e8d1a8a7p+1022,0x1.099e8473fc73bp+1023,-0x1.c3e4768817533p+1023,0x0.13028ec8321f5p-1022,-0x1.0e4ad8605b939p+1022};
double o=77;
TEST("R094_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double b[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double o=77;
TEST("R095_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double b[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double o=77;
TEST("R095_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double o=77;
TEST("R095_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fc1ff30f36423p+1023)));
}
{
double a[]={0x1.fc1ff30f36423p+1023,-0x1.2d479be9e1aafp-1};
double o=77;
TEST("R095_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fc1ff30f36423p+1023)));
}
{
double a[]={0x1.301540a349a1bp+1023};
double b[]={0x1.f35447dec6d14p+0};
double o=77;
TEST("R096_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.301540a349a1bp+1023};
double b[]={0x1.f35447dec6d14p+0};
double o=77;
TEST("R096_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.301540a349a1bp+1023)));
}
{
double a[]={0x1.301540a349a1bp+1023};
double o=77;
TEST("R096_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.301540a349a1bp+1023)));
}
{
double a[]={0x1.301540a349a1bp+1023};
double o=77;
TEST("R096_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.301540a349a1bp+1023)));
}
{
double a[]={0x1.e866491e184ecp-91,0x1.d40ce104b4e5ap+0,0x1.d7c48f3a63ef8p-1021,0x1.13a6f355c5e3bp-389,-0x1.e878951bf1ce2p+503,0x1.ed0e28a1a8279p+0,0x1.d11555cf54a70p-1021,0x1.a569606fc1b48p+1022};
double b[]={-0x1.43143dbb609d7p+0,-0x1.ee9b3c7b21e35p+1023,0x1.32eb4babb5dffp+1023,0x1.4ebf8fefe56e4p+756,-0x1.fdab18b03d37dp+0,0x1.9ed803ac4f6ccp-361,0x1.e71a71b9cbfd3p-1022,0x1.c5f5210e76691p+1022};
double o=77;
TEST("R097_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e866491e184ecp-91,0x1.d40ce104b4e5ap+0,0x1.d7c48f3a63ef8p-1021,0x1.13a6f355c5e3bp-389,-0x1.e878951bf1ce2p+503,0x1.ed0e28a1a8279p+0,0x1.d11555cf54a70p-1021,0x1.a569606fc1b48p+1022};
double b[]={-0x1.43143dbb609d7p+0,-0x1.ee9b3c7b21e35p+1023,0x1.32eb4babb5dffp+1023,0x1.4ebf8fefe56e4p+756,-0x1.fdab18b03d37dp+0,0x1.9ed803ac4f6ccp-361,0x1.e71a71b9cbfd3p-1022,0x1.c5f5210e76691p+1022};
double o=77;
TEST("R097_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e866491e184ecp-91,0x1.d40ce104b4e5ap+0,0x1.d7c48f3a63ef8p-1021,0x1.13a6f355c5e3bp-389,-0x1.e878951bf1ce2p+503,0x1.ed0e28a1a8279p+0,0x1.d11555cf54a70p-1021,0x1.a569606fc1b48p+1022};
double o=77;
TEST("R097_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a569606fc1b48p+1022)));
}
{
double a[]={0x1.e866491e184ecp-91,0x1.d40ce104b4e5ap+0,0x1.d7c48f3a63ef8p-1021,0x1.13a6f355c5e3bp-389,-0x1.e878951bf1ce2p+503,0x1.ed0e28a1a8279p+0,0x1.d11555cf54a70p-1021,0x1.a569606fc1b48p+1022};
double o=77;
TEST("R097_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a569606fc1b48p+1022)));
}
{
double a[]={0x1.d6bcc15b594fdp-1021,0x1.d6bcc15b594fdp-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R098_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.d6bcc15b594fdp-1021,0x1.d6bcc15b594fdp-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R098_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.d6bcc15b594fdp-1021,0x1.d6bcc15b594fdp-1021,0x1p+0};
double o=77;
TEST("R098_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.d6bcc15b594fdp-1021,0x1.d6bcc15b594fdp-1021,0x1p+0};
double o=77;
TEST("R098_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.adea00263a96ep+1022,-0x1.fcf273e18b80bp-1022,-0x1.0896df6960a4ep-1022,0x1.87dfa5292ffb7p+0};
double b[]={-0x1.23418cc0bb4e7p-566,-0x1.060c0a6f458e3p-1,-0x1.8a63d87b6dde9p-1021,-0x1.f3f19d750103bp-1022};
double o=77;
TEST("R099_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.e91f12f520711p+456)));
}
{
double a[]={0x1.adea00263a96ep+1022,-0x1.fcf273e18b80bp-1022,-0x1.0896df6960a4ep-1022,0x1.87dfa5292ffb7p+0};
double b[]={-0x1.23418cc0bb4e7p-566,-0x1.060c0a6f458e3p-1,-0x1.8a63d87b6dde9p-1021,-0x1.f3f19d750103bp-1022};
double o=77;
TEST("R099_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.adea00263a96ep+1022)));
}
{
double a[]={0x1.adea00263a96ep+1022,-0x1.fcf273e18b80bp-1022,-0x1.0896df6960a4ep-1022,0x1.87dfa5292ffb7p+0};
double o=77;
TEST("R099_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.adea00263a96ep+1022)));
}
{
double a[]={0x1.adea00263a96ep+1022,-0x1.fcf273e18b80bp-1022,-0x1.0896df6960a4ep-1022,0x1.87dfa5292ffb7p+0};
double o=77;
TEST("R099_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.adea00263a96ep+1022)));
}
{
double a[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double b[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double o=77;
TEST("R100_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double b[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double o=77;
TEST("R100_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double o=77;
TEST("R100_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05483d17233e7p+1023)));
}
{
double a[]={0x1.1cb4575895678p-1,0x1.3c45d0ff0b95bp+829,0x1.05483d17233e7p+1023,0x0.5eb2abcbdc6d8p-1022,-0x1.b00f9fc2cf13ep-1022,-0x1.63d1abfc64a90p-1022,-0x1.8c952d35a2af0p-1021,-0x1.d639033ba9499p-1022};
double o=77;
TEST("R100_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05483d17233e7p+1023)));
}
{
double a[]={-0x1.21b53abc6d96cp-1022};
double b[]={0x1.474f3d1113d09p-1022};
double o=77;
TEST("R101_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x0.0p+0)));
}
{
double a[]={-0x1.21b53abc6d96cp-1022};
double b[]={0x1.474f3d1113d09p-1022};
double o=77;
TEST("R101_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.34823be6c0b3ap-1021)));
}
{
double a[]={-0x1.21b53abc6d96cp-1022};
double o=77;
TEST("R101_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.21b53abc6d96cp-1022)));
}
{
double a[]={-0x1.21b53abc6d96cp-1022};
double o=77;
TEST("R101_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.21b53abc6d96cp-1022)));
}
{
double a[]={0x1.9016ab42069d5p-1022,-0x1.4dffbbb6817a4p-1022,0x1.0687c99700e12p-703,0x1.eae4fdcd5aeddp-1,0x1.c8bed21674aa3p+1022,0x1.93cd1fe154ea5p+0,-0x0.247b4c6da366fp-1022,-0x1.7a76f5f4d91edp+1022};
double b[]={0x1.ce345aa79329ap+0,-0x1.ae71787e1265fp+0,-0x1.ccf038020d884p-1022,-0x1.392f75e173964p+1023,0x1.e9b89bfb46795p+0,0x1.cd9b6708f3890p+389,0x1.76a715c2760c5p+411,0x1.2d87b15e6adc9p+470};
double o=77;
TEST("R102_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.9016ab42069d5p-1022,-0x1.4dffbbb6817a4p-1022,0x1.0687c99700e12p-703,0x1.eae4fdcd5aeddp-1,0x1.c8bed21674aa3p+1022,0x1.93cd1fe154ea5p+0,-0x0.247b4c6da366fp-1022,-0x1.7a76f5f4d91edp+1022};
double b[]={0x1.ce345aa79329ap+0,-0x1.ae71787e1265fp+0,-0x1.ccf038020d884p-1022,-0x1.392f75e173964p+1023,0x1.e9b89bfb46795p+0,0x1.cd9b6708f3890p+389,0x1.76a715c2760c5p+411,0x1.2d87b15e6adc9p+470};
double o=77;
TEST("R102_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.af55380ef2d43p+1023)));
}
{
double a[]={0x1.9016ab42069d5p-1022,-0x1.4dffbbb6817a4p-1022,0x1.0687c99700e12p-703,0x1.eae4fdcd5aeddp-1,0x1.c8bed21674aa3p+1022,0x1.93cd1fe154ea5p+0,-0x0.247b4c6da366fp-1022,-0x1.7a76f5f4d91edp+1022};
double o=77;
TEST("R102_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2895e47538ffap+1023)));
}
{
double a[]={0x1.9016ab42069d5p-1022,-0x1.4dffbbb6817a4p-1022,0x1.0687c99700e12p-703,0x1.eae4fdcd5aeddp-1,0x1.c8bed21674aa3p+1022,0x1.93cd1fe154ea5p+0,-0x0.247b4c6da366fp-1022,-0x1.7a76f5f4d91edp+1022};
double o=77;
TEST("R102_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a19ae405a6e48p+1023)));
}
{
double a[]={-0x1.03eeb36261baap+576,-0x1.17913259d567cp+765,0x1.671f0d69dd1cfp-1022,-0x1.e845e373eb71ap-1021};
double b[]={0x0.c056f4c4cda0ep-1022,0x1.65cca96e4ebcep-1,0x1.169cd91e05ad0p-1,-0x1.b46d4f12119e6p+1022};
double o=77;
TEST("R103_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.86bcfbf2b6cd3p+764)));
}
{
double a[]={-0x1.03eeb36261baap+576,-0x1.17913259d567cp+765,0x1.671f0d69dd1cfp-1022,-0x1.e845e373eb71ap-1021};
double b[]={0x0.c056f4c4cda0ep-1022,0x1.65cca96e4ebcep-1,0x1.169cd91e05ad0p-1,-0x1.b46d4f12119e6p+1022};
double o=77;
TEST("R103_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b46d4f12119e6p+1022)));
}
{
double a[]={-0x1.03eeb36261baap+576,-0x1.17913259d567cp+765,0x1.671f0d69dd1cfp-1022,-0x1.e845e373eb71ap-1021};
double o=77;
TEST("R103_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.17913259d567cp+765)));
}
{
double a[]={-0x1.03eeb36261baap+576,-0x1.17913259d567cp+765,0x1.671f0d69dd1cfp-1022,-0x1.e845e373eb71ap-1021};
double o=77;
TEST("R103_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.17913259d567cp+765)));
}
{
double a[]={-0x1.eb1fbdc205487p-667,-0x1.b77a9bdb8dae5p-1021,0x1.4a32c225da9e6p-1022,-0x1.5b19a79951479p-1};
double b[]={-0x0.9ca7869c96c01p-1022,0x1.740159daa30edp+1022,0x1.b9d6bca0fee91p+1022,0x1.a5c9523245dbep-1021};
double o=77;
TEST("R104_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.61ad471f64159p+1)));
}
{
double a[]={-0x1.eb1fbdc205487p-667,-0x1.b77a9bdb8dae5p-1021,0x1.4a32c225da9e6p-1022,-0x1.5b19a79951479p-1};
double b[]={-0x0.9ca7869c96c01p-1022,0x1.740159daa30edp+1022,0x1.b9d6bca0fee91p+1022,0x1.a5c9523245dbep-1021};
double o=77;
TEST("R104_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.20cb700dcd4f4p+1023)));
}
{
double a[]={-0x1.eb1fbdc205487p-667,-0x1.b77a9bdb8dae5p-1021,0x1.4a32c225da9e6p-1022,-0x1.5b19a79951479p-1};
double o=77;
TEST("R104_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5b19a79951479p-1)));
}
{
double a[]={-0x1.eb1fbdc205487p-667,-0x1.b77a9bdb8dae5p-1021,0x1.4a32c225da9e6p-1022,-0x1.5b19a79951479p-1};
double o=77;
TEST("R104_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5b19a79951479p-1)));
}
{
double a[]={-0x0.bfbe5234e83dfp-1022,-0x0.bfbe5234e83dfp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R105_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.bfbe5234e83dfp-1022,-0x0.bfbe5234e83dfp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R105_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x0.bfbe5234e83dfp-1022,-0x0.bfbe5234e83dfp-1022,0x1p+0};
double o=77;
TEST("R105_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.bfbe5234e83dfp-1022,-0x0.bfbe5234e83dfp-1022,0x1p+0};
double o=77;
TEST("R105_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.fbb8ae9438444p+0,0x1.db3e6d6a49c6bp+0,-0x1.6caac08401dd0p-1022,-0x0.a909337e49ef9p-1022,0x1.25607a93c53b5p+1023,-0x1.c40b061b43076p-1,0x1.cd692e1f2da3fp-1022};
double b[]={0x1.9bd63e1f0f360p+0,-0x1.d8baddb29d1c7p-1,-0x1.301371500ec93p-1,-0x0.903d361df4c8ap-1022,-0x1.7f778382f2434p-1022,-0x0.5e7b941f553ccp-1022,-0x1.c1198acca7c4bp-1021};
double o=77;
TEST("R106_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.f4e9345aba93fp+0)));
}
{
double a[]={0x1.fbb8ae9438444p+0,0x1.db3e6d6a49c6bp+0,-0x1.6caac08401dd0p-1022,-0x0.a909337e49ef9p-1022,0x1.25607a93c53b5p+1023,-0x1.c40b061b43076p-1,0x1.cd692e1f2da3fp-1022};
double b[]={0x1.9bd63e1f0f360p+0,-0x1.d8baddb29d1c7p-1,-0x1.301371500ec93p-1,-0x0.903d361df4c8ap-1022,-0x1.7f778382f2434p-1022,-0x0.5e7b941f553ccp-1022,-0x1.c1198acca7c4bp-1021};
double o=77;
TEST("R106_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.25607a93c53b5p+1023)));
}
{
double a[]={0x1.fbb8ae9438444p+0,0x1.db3e6d6a49c6bp+0,-0x1.6caac08401dd0p-1022,-0x0.a909337e49ef9p-1022,0x1.25607a93c53b5p+1023,-0x1.c40b061b43076p-1,0x1.cd692e1f2da3fp-1022};
double o=77;
TEST("R106_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.25607a93c53b5p+1023)));
}
{
double a[]={0x1.fbb8ae9438444p+0,0x1.db3e6d6a49c6bp+0,-0x1.6caac08401dd0p-1022,-0x0.a909337e49ef9p-1022,0x1.25607a93c53b5p+1023,-0x1.c40b061b43076p-1,0x1.cd692e1f2da3fp-1022};
double o=77;
TEST("R106_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.25607a93c53b5p+1023)));
}
{
double a[]={-0x1.a467ea9f3bfeep-1021,-0x0.d1cf2f37accbbp-1022,0x1.c156813891e96p+1022,-0x1.35d70165bed8ap+729,-0x1.e1711c4e00793p-1021,-0x1.4b2486c6ea8e2p+0,-0x1.fd6a396882430p+1022};
double b[]={-0x1.ab9a5d1f9525cp+1023,0x1.ca7ea9d150ecfp+1022,0x1.23355e076f9f4p-508,0x1.b56fa5cdebdd1p-1021,-0x0.5380d50f86788p-1022,-0x1.cf809df8f084cp+1022,-0x1.648b237dfd0cfp-1022};
double o=77;
TEST("R107_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2bc6b72e476a7p+1023)));
}
{
double a[]={-0x1.a467ea9f3bfeep-1021,-0x0.d1cf2f37accbbp-1022,0x1.c156813891e96p+1022,-0x1.35d70165bed8ap+729,-0x1.e1711c4e00793p-1021,-0x1.4b2486c6ea8e2p+0,-0x1.fd6a396882430p+1022};
double b[]={-0x1.ab9a5d1f9525cp+1023,0x1.ca7ea9d150ecfp+1022,0x1.23355e076f9f4p-508,0x1.b56fa5cdebdd1p-1021,-0x0.5380d50f86788p-1022,-0x1.cf809df8f084cp+1022,-0x1.648b237dfd0cfp-1022};
double o=77;
TEST("R107_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a467ea9f3bfeep-1021,-0x0.d1cf2f37accbbp-1022,0x1.c156813891e96p+1022,-0x1.35d70165bed8ap+729,-0x1.e1711c4e00793p-1021,-0x1.4b2486c6ea8e2p+0,-0x1.fd6a396882430p+1022};
double o=77;
TEST("R107_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.53a29916ada37p+1023)));
}
{
double a[]={-0x1.a467ea9f3bfeep-1021,-0x0.d1cf2f37accbbp-1022,0x1.c156813891e96p+1022,-0x1.35d70165bed8ap+729,-0x1.e1711c4e00793p-1021,-0x1.4b2486c6ea8e2p+0,-0x1.fd6a396882430p+1022};
double o=77;
TEST("R107_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.df605d508a163p+1023)));
}
{
double a[]={-0x1.83dc9857f6acfp-702,-0x1.bd37f1bf7f18cp+0};
double b[]={-0x1.9121d623382b7p+1022,-0x1.cbfa121b52f54p-1021};
double o=77;
TEST("R108_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2fdfe740982c1p+321)));
}
{
double a[]={-0x1.83dc9857f6acfp-702,-0x1.bd37f1bf7f18cp+0};
double b[]={-0x1.9121d623382b7p+1022,-0x1.cbfa121b52f54p-1021};
double o=77;
TEST("R108_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9121d623382b7p+1022)));
}
{
double a[]={-0x1.83dc9857f6acfp-702,-0x1.bd37f1bf7f18cp+0};
double o=77;
TEST("R108_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bd37f1bf7f18cp+0)));
}
{
double a[]={-0x1.83dc9857f6acfp-702,-0x1.bd37f1bf7f18cp+0};
double o=77;
TEST("R108_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bd37f1bf7f18cp+0)));
}
{
double a[]={0x1.8917b4fe1de36p+0,0x0.921ec13609bb7p-1022,0x1.c2585d0d6ae08p-1021,-0x1.d05f2f2a17036p-1022,0x1.6ec52294ea430p+1023,-0x1.1db423f85ca23p+0,-0x1.364a3f1aecbd7p-1,-0x0.afe8af44530cdp-1022};
double b[]={0x1.8cf89fe17b25ap+1022,0x0.2e167393444bap-1022,0x1.eef28fa49f5a5p-1,0x1.25c244f3941f6p+0,-0x0.63213389c70f5p-1022,-0x1.13ed64998e242p-1,-0x1.cea8133e4ec48p-1022,-0x1.97137bb964cf0p-1};
double o=77;
TEST("R109_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.30c7383830606p+1023)));
}
{
double a[]={0x1.8917b4fe1de36p+0,0x0.921ec13609bb7p-1022,0x1.c2585d0d6ae08p-1021,-0x1.d05f2f2a17036p-1022,0x1.6ec52294ea430p+1023,-0x1.1db423f85ca23p+0,-0x1.364a3f1aecbd7p-1,-0x0.afe8af44530cdp-1022};
double b[]={0x1.8cf89fe17b25ap+1022,0x0.2e167393444bap-1022,0x1.eef28fa49f5a5p-1,0x1.25c244f3941f6p+0,-0x0.63213389c70f5p-1022,-0x1.13ed64998e242p-1,-0x1.cea8133e4ec48p-1022,-0x1.97137bb964cf0p-1};
double o=77;
TEST("R109_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a108890853e0bp+1023)));
}
{
double a[]={0x1.8917b4fe1de36p+0,0x0.921ec13609bb7p-1022,0x1.c2585d0d6ae08p-1021,-0x1.d05f2f2a17036p-1022,0x1.6ec52294ea430p+1023,-0x1.1db423f85ca23p+0,-0x1.364a3f1aecbd7p-1,-0x0.afe8af44530cdp-1022};
double o=77;
TEST("R109_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6ec52294ea430p+1023)));
}
{
double a[]={0x1.8917b4fe1de36p+0,0x0.921ec13609bb7p-1022,0x1.c2585d0d6ae08p-1021,-0x1.d05f2f2a17036p-1022,0x1.6ec52294ea430p+1023,-0x1.1db423f85ca23p+0,-0x1.364a3f1aecbd7p-1,-0x0.afe8af44530cdp-1022};
double o=77;
TEST("R109_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6ec52294ea430p+1023)));
}
{
double a[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double b[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double o=77;
TEST("R110_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double b[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double o=77;
TEST("R110_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double o=77;
TEST("R110_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2031a29625738p+1023)));
}
{
double a[]={0x1.a9a2b658951afp+624,0x1.01cdb529d8e7cp+0,0x1.25a990cf0337fp-1,0x1.a2bbc9a8111b7p-1022,0x0.2b35ee6a879d0p-1022,-0x1.2f54384627e87p+153,-0x1.2031a29625738p+1023,0x0.180e827227a58p-1022};
double o=77;
TEST("R110_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2031a29625738p+1023)));
}
{
double a[]={0x1.52eb25f2904d9p+0};
double b[]={0x1.fcce01fe291c3p+1022};
double o=77;
TEST("R111_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.50cdad94a3365p+1023)));
}
{
double a[]={0x1.52eb25f2904d9p+0};
double b[]={0x1.fcce01fe291c3p+1022};
double o=77;
TEST("R111_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fcce01fe291c3p+1022)));
}
{
double a[]={0x1.52eb25f2904d9p+0};
double o=77;
TEST("R111_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.52eb25f2904d9p+0)));
}
{
double a[]={0x1.52eb25f2904d9p+0};
double o=77;
TEST("R111_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.52eb25f2904d9p+0)));
}
{
double a[]={0x1.7fc638de80f7bp-1,0x1.7fc638de80f7bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R112_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.7fc638de80f7bp-1,0x1.7fc638de80f7bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R112_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c473ddd7bd883p+0)));
}
{
double a[]={0x1.7fc638de80f7bp-1,0x1.7fc638de80f7bp-1,0x1p+0};
double o=77;
TEST("R112_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.751097ef5fd52p+0)));
}
{
double a[]={0x1.7fc638de80f7bp-1,0x1.7fc638de80f7bp-1,0x1p+0};
double o=77;
TEST("R112_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3fe31c6f407bep+1)));
}
{
double a[]={0x1.f39684778294bp-1,0x1.44eecc9f268f2p+0,0x1.e9b7c3c0173ebp-1022,0x0.6051a21011596p-1022,-0x1.b6225e9dad318p+53,-0x1.04452fa062ceap-1021,0x1.93be8759919b9p-1021,-0x1.02fdfbf51ee1dp+1023};
double b[]={0x1.650dad9f96ee2p+1022,-0x1.27c44042c6991p-1021,0x1.2d5882031f930p-1,-0x1.d377f253d5084p-331,-0x1.3b04b2f827a4dp+1022,0x1.a054b98995e7fp-1,0x1.c9287d487b5c1p+857,0x1.f8d403194ac0cp-1022};
double o=77;
TEST("R113_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f39684778294bp-1,0x1.44eecc9f268f2p+0,0x1.e9b7c3c0173ebp-1022,0x0.6051a21011596p-1022,-0x1.b6225e9dad318p+53,-0x1.04452fa062ceap-1021,0x1.93be8759919b9p-1021,-0x1.02fdfbf51ee1dp+1023};
double b[]={0x1.650dad9f96ee2p+1022,-0x1.27c44042c6991p-1021,0x1.2d5882031f930p-1,-0x1.d377f253d5084p-331,-0x1.3b04b2f827a4dp+1022,0x1.a054b98995e7fp-1,0x1.c9287d487b5c1p+857,0x1.f8d403194ac0cp-1022};
double o=77;
TEST("R113_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5fcad6ca12f1bp+1023)));
}
{
double a[]={0x1.f39684778294bp-1,0x1.44eecc9f268f2p+0,0x1.e9b7c3c0173ebp-1022,0x0.6051a21011596p-1022,-0x1.b6225e9dad318p+53,-0x1.04452fa062ceap-1021,0x1.93be8759919b9p-1021,-0x1.02fdfbf51ee1dp+1023};
double o=77;
TEST("R113_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.02fdfbf51ee1dp+1023)));
}
{
double a[]={0x1.f39684778294bp-1,0x1.44eecc9f268f2p+0,0x1.e9b7c3c0173ebp-1022,0x0.6051a21011596p-1022,-0x1.b6225e9dad318p+53,-0x1.04452fa062ceap-1021,0x1.93be8759919b9p-1021,-0x1.02fdfbf51ee1dp+1023};
double o=77;
TEST("R113_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.02fdfbf51ee1dp+1023)));
}
{
double a[]={0x1.43a045fb358dap-1022,0x1.0922e39bff251p+0,0x1.94028daf16c08p-1,0x0.5e266ccccc251p-1022,-0x1.e7068ac0a4224p+0,-0x1.7a1568e56ecfdp+1022,0x1.bfaba6f8826dap-1022};
double b[]={-0x1.104939f5e0c32p-1,0x1.bcf020efdb0c7p-1021,0x1.3ce84e3a1536ep-1022,0x1.c14f7c0714cb7p-1022,-0x1.1c9c348a95e09p+1022,0x1.4e3de7dffaef0p-1021,0x1.d5fc387acd5fbp-1022};
double o=77;
TEST("R114_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0eba36ef9f290p+1023)));
}
{
double a[]={0x1.43a045fb358dap-1022,0x1.0922e39bff251p+0,0x1.94028daf16c08p-1,0x0.5e266ccccc251p-1022,-0x1.e7068ac0a4224p+0,-0x1.7a1568e56ecfdp+1022,0x1.bfaba6f8826dap-1022};
double b[]={-0x1.104939f5e0c32p-1,0x1.bcf020efdb0c7p-1021,0x1.3ce84e3a1536ep-1022,0x1.c14f7c0714cb7p-1022,-0x1.1c9c348a95e09p+1022,0x1.4e3de7dffaef0p-1021,0x1.d5fc387acd5fbp-1022};
double o=77;
TEST("R114_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d93bd74343220p+1022)));
}
{
double a[]={0x1.43a045fb358dap-1022,0x1.0922e39bff251p+0,0x1.94028daf16c08p-1,0x0.5e266ccccc251p-1022,-0x1.e7068ac0a4224p+0,-0x1.7a1568e56ecfdp+1022,0x1.bfaba6f8826dap-1022};
double o=77;
TEST("R114_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7a1568e56ecfdp+1022)));
}
{
double a[]={0x1.43a045fb358dap-1022,0x1.0922e39bff251p+0,0x1.94028daf16c08p-1,0x0.5e266ccccc251p-1022,-0x1.e7068ac0a4224p+0,-0x1.7a1568e56ecfdp+1022,0x1.bfaba6f8826dap-1022};
double o=77;
TEST("R114_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7a1568e56ecfdp+1022)));
}
{
double a[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double b[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double o=77;
TEST("R115_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e2dc4bed57bc4p+655)));
}
{
double a[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double b[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double o=77;
TEST("R115_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double o=77;
TEST("R115_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f137834d01d01p+327)));
}
{
double a[]={-0x1.f137834d01d01p+327,0x1.60bef55104a05p-1022};
double o=77;
TEST("R115_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f137834d01d01p+327)));
}
{
double a[]={0x1.43dbc785aff08p+1022};
double b[]={0x1.981066aa35d69p-535};
double o=77;
TEST("R116_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.021d82cd37280p+488)));
}
{
double a[]={0x1.43dbc785aff08p+1022};
double b[]={0x1.981066aa35d69p-535};
double o=77;
TEST("R116_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43dbc785aff08p+1022)));
}
{
double a[]={0x1.43dbc785aff08p+1022};
double o=77;
TEST("R116_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43dbc785aff08p+1022)));
}
{
double a[]={0x1.43dbc785aff08p+1022};
double o=77;
TEST("R116_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43dbc785aff08p+1022)));
}
{
double a[]={0x1.1968447b3810ep-1022,0x1.eeaf79cf37681p-910,-0x1.cdb63ecff7bd7p-974};
double b[]={-0x1.c4969d09ea93ep-1,0x1.f76b7c8186319p-1021,0x1.5a0e205a0a186p-1022};
double o=77;
TEST("R117_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,-0x0.f8c0d450c3db4p-1022)));
}
{
double a[]={0x1.1968447b3810ep-1022,0x1.eeaf79cf37681p-910,-0x1.cdb63ecff7bd7p-974};
double b[]={-0x1.c4969d09ea93ep-1,0x1.f76b7c8186319p-1021,0x1.5a0e205a0a186p-1022};
double o=77;
TEST("R117_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c4969d09ea93ep-1)));
}
{
double a[]={0x1.1968447b3810ep-1022,0x1.eeaf79cf37681p-910,-0x1.cdb63ecff7bd7p-974};
double o=77;
TEST("R117_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eeaf79cf37681p-910)));
}
{
double a[]={0x1.1968447b3810ep-1022,0x1.eeaf79cf37681p-910,-0x1.cdb63ecff7bd7p-974};
double o=77;
TEST("R117_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eeaf79cf37681p-910)));
}
{
double a[]={-0x1.db80e36d6cb5cp-1022};
double b[]={-0x0.6a9f18f6ab880p-1022};
double o=77;
TEST("R118_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.db80e36d6cb5cp-1022};
double b[]={-0x0.6a9f18f6ab880p-1022};
double o=77;
TEST("R118_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.70e1ca76c12dcp-1022)));
}
{
double a[]={-0x1.db80e36d6cb5cp-1022};
double o=77;
TEST("R118_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.db80e36d6cb5cp-1022)));
}
{
double a[]={-0x1.db80e36d6cb5cp-1022};
double o=77;
TEST("R118_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.db80e36d6cb5cp-1022)));
}
{
double a[]={-0x1.32a25b152133fp-1,-0x1.32a25b152133fp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R119_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.32a25b152133fp-1,-0x1.32a25b152133fp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R119_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a60014bbbd24cp+0)));
}
{
double a[]={-0x1.32a25b152133fp-1,-0x1.32a25b152133fp-1,0x1p+0};
double o=77;
TEST("R119_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4f7b6d99c6241p+0)));
}
{
double a[]={-0x1.32a25b152133fp-1,-0x1.32a25b152133fp-1,0x1p+0};
double o=77;
TEST("R119_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.19512d8a909a0p+1)));
}
{
double a[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double b[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double o=77;
TEST("R120_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double b[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double o=77;
TEST("R120_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double o=77;
TEST("R120_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ee89dc5c7e5ecp+1022)));
}
{
double a[]={0x1.ee89dc5c7e5ecp+1022,-0x1.2a4c1f998a5aep+0};
double o=77;
TEST("R120_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ee89dc5c7e5ecp+1022)));
}
{
double a[]={-0x1.43c39c4888943p-1021,0x1.d7d9ca7a7411dp-1022,-0x1.769551a483b73p-1022};
double b[]={-0x1.956fe1fbc0185p+0,-0x1.0b02c2c7f4d69p-1,-0x1.a995cf9008a1ap+1023};
double o=77;
TEST("R121_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.375c8c9410877p+2)));
}
{
double a[]={-0x1.43c39c4888943p-1021,0x1.d7d9ca7a7411dp-1022,-0x1.769551a483b73p-1022};
double b[]={-0x1.956fe1fbc0185p+0,-0x1.0b02c2c7f4d69p-1,-0x1.a995cf9008a1ap+1023};
double o=77;
TEST("R121_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a995cf9008a1ap+1023)));
}
{
double a[]={-0x1.43c39c4888943p-1021,0x1.d7d9ca7a7411dp-1022,-0x1.769551a483b73p-1022};
double o=77;
TEST("R121_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ba395d1930727p-1021)));
}
{
double a[]={-0x1.43c39c4888943p-1021,0x1.d7d9ca7a7411dp-1022,-0x1.769551a483b73p-1022};
double o=77;
TEST("R121_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.757d952c023c6p-1020)));
}
{
double a[]={0x1.f7d8cceea1460p-1022,0x1.860da80a83656p-1,0x1.71b9d722807dap+1022,0x1.9f1ec778b4f52p-1021};
double b[]={-0x1.725a7392766f2p-1,-0x1.97f0bb599bfb3p-1,0x1.ebb7fb5010f62p-1,-0x1.48a50a1a4a644p+1022};
double o=77;
TEST("R122_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.63149336674dfp+1022)));
}
{
double a[]={0x1.f7d8cceea1460p-1022,0x1.860da80a83656p-1,0x1.71b9d722807dap+1022,0x1.9f1ec778b4f52p-1021};
double b[]={-0x1.725a7392766f2p-1,-0x1.97f0bb599bfb3p-1,0x1.ebb7fb5010f62p-1,-0x1.48a50a1a4a644p+1022};
double o=77;
TEST("R122_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eead1f2ca8610p+1022)));
}
{
double a[]={0x1.f7d8cceea1460p-1022,0x1.860da80a83656p-1,0x1.71b9d722807dap+1022,0x1.9f1ec778b4f52p-1021};
double o=77;
TEST("R122_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.71b9d722807dap+1022)));
}
{
double a[]={0x1.f7d8cceea1460p-1022,0x1.860da80a83656p-1,0x1.71b9d722807dap+1022,0x1.9f1ec778b4f52p-1021};
double o=77;
TEST("R122_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.71b9d722807dap+1022)));
}
{
double a[]={0x1.82bc745696cd0p+1023,0x0.f840a8076f6bdp-1022,-0x1.cdfdca2316e55p-1022};
double b[]={-0x1.ffa7cb5fdb6c8p+1023,-0x1.13e76e230be81p-1021,0x1.8fec9d6c2584dp+1023};
double o=77;
TEST("R123_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.82bc745696cd0p+1023,0x0.f840a8076f6bdp-1022,-0x1.cdfdca2316e55p-1022};
double b[]={-0x1.ffa7cb5fdb6c8p+1023,-0x1.13e76e230be81p-1021,0x1.8fec9d6c2584dp+1023};
double o=77;
TEST("R123_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.82bc745696cd0p+1023,0x0.f840a8076f6bdp-1022,-0x1.cdfdca2316e55p-1022};
double o=77;
TEST("R123_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.82bc745696cd0p+1023)));
}
{
double a[]={0x1.82bc745696cd0p+1023,0x0.f840a8076f6bdp-1022,-0x1.cdfdca2316e55p-1022};
double o=77;
TEST("R123_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.82bc745696cd0p+1023)));
}
{
double a[]={0x1.7f2493f9fca98p-1,-0x1.94c8d78b6a76bp+1023,-0x1.40f870b417b0cp-180,0x0.0f5213af07780p-1022,-0x1.ab1840f3cb6c5p+839,-0x1.a0a61d72056c4p+1023};
double b[]={-0x1.a8162fbfbc46bp-1,0x0.01157dbfceb27p-1022,0x0.bfc5f9f7461cfp-1022,0x0.22c522fa68e71p-1022,-0x1.ccb38948b3565p-700,-0x1.c1d4b02b38d74p+878};
double o=77;
TEST("R124_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.7f2493f9fca98p-1,-0x1.94c8d78b6a76bp+1023,-0x1.40f870b417b0cp-180,0x0.0f5213af07780p-1022,-0x1.ab1840f3cb6c5p+839,-0x1.a0a61d72056c4p+1023};
double b[]={-0x1.a8162fbfbc46bp-1,0x0.01157dbfceb27p-1022,0x0.bfc5f9f7461cfp-1022,0x0.22c522fa68e71p-1022,-0x1.ccb38948b3565p-700,-0x1.c1d4b02b38d74p+878};
double o=77;
TEST("R124_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.7f2493f9fca98p-1,-0x1.94c8d78b6a76bp+1023,-0x1.40f870b417b0cp-180,0x0.0f5213af07780p-1022,-0x1.ab1840f3cb6c5p+839,-0x1.a0a61d72056c4p+1023};
double o=77;
TEST("R124_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.7f2493f9fca98p-1,-0x1.94c8d78b6a76bp+1023,-0x1.40f870b417b0cp-180,0x0.0f5213af07780p-1022,-0x1.ab1840f3cb6c5p+839,-0x1.a0a61d72056c4p+1023};
double o=77;
TEST("R124_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double b[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double o=77;
TEST("R125_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double b[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double o=77;
TEST("R125_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double o=77;
TEST("R125_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2bb5d3dc25fccp+1022)));
}
{
double a[]={-0x1.8d269ae76ff6ep+538,0x1.df25770e396ffp+0,-0x1.a34dd334ec02fp-1021,0x1.24c5f2c00e9a8p+0,-0x0.34a138dc0b1a7p-1022,-0x1.2bb5d3dc25fccp+1022};
double o=77;
TEST("R125_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2bb5d3dc25fccp+1022)));
}
{
double a[]={-0x1.494e614d68942p+1023,-0x1.494e614d68942p+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R126_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.494e614d68942p+1023,-0x1.494e614d68942p+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R126_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d1b591bb05171p+1023)));
}
{
double a[]={-0x1.494e614d68942p+1023,-0x1.494e614d68942p+1023,0x1p+0};
double o=77;
TEST("R126_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d1b591bb05171p+1023)));
}
{
double a[]={-0x1.494e614d68942p+1023,-0x1.494e614d68942p+1023,0x1p+0};
double o=77;
TEST("R126_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c316977a8e515p-1,-0x1.eb599aa17d777p-1022,0x1.246ce00a2aa32p-1022,0x1.df6f176bcb6f1p+1023,-0x1.f1143ee4882eep-1,-0x1.b77396c687c71p+1022};
double b[]={-0x1.22b9bb342146fp-1021,0x1.a5d165841692ep-1,0x1.63171168830b2p-1022,-0x1.e51b2eba3cb53p+0,-0x1.de08302221bcbp+1023,-0x1.1f794c6897a03p+0};
double o=77;
TEST("R127_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.8b523cd76d539p+1022)));
}
{
double a[]={-0x1.c316977a8e515p-1,-0x1.eb599aa17d777p-1022,0x1.246ce00a2aa32p-1022,0x1.df6f176bcb6f1p+1023,-0x1.f1143ee4882eep-1,-0x1.b77396c687c71p+1022};
double b[]={-0x1.22b9bb342146fp-1021,0x1.a5d165841692ep-1,0x1.63171168830b2p-1022,-0x1.e51b2eba3cb53p+0,-0x1.de08302221bcbp+1023,-0x1.1f794c6897a03p+0};
double o=77;
TEST("R127_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c316977a8e515p-1,-0x1.eb599aa17d777p-1022,0x1.246ce00a2aa32p-1022,0x1.df6f176bcb6f1p+1023,-0x1.f1143ee4882eep-1,-0x1.b77396c687c71p+1022};
double o=77;
TEST("R127_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c316977a8e515p-1,-0x1.eb599aa17d777p-1022,0x1.246ce00a2aa32p-1022,0x1.df6f176bcb6f1p+1023,-0x1.f1143ee4882eep-1,-0x1.b77396c687c71p+1022};
double o=77;
TEST("R127_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.43d64dd3d462ep-1021,0x1.e9494f832211dp-1021};
double b[]={-0x1.a27b1a08c2be6p+803,-0x1.1f32a02486512p-850};
double o=77;
TEST("R128_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.08afd1fd0f41dp-217)));
}
{
double a[]={-0x1.43d64dd3d462ep-1021,0x1.e9494f832211dp-1021};
double b[]={-0x1.a27b1a08c2be6p+803,-0x1.1f32a02486512p-850};
double o=77;
TEST("R128_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a27b1a08c2be6p+803)));
}
{
double a[]={-0x1.43d64dd3d462ep-1021,0x1.e9494f832211dp-1021};
double o=77;
TEST("R128_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.255f92545ca7ep-1020)));
}
{
double a[]={-0x1.43d64dd3d462ep-1021,0x1.e9494f832211dp-1021};
double o=77;
TEST("R128_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.968fceab7b3a6p-1020)));
}
{
double a[]={-0x1.5314cc9013fe2p+1022,-0x1.f4d853007d01bp+1022};
double b[]={-0x1.143fd91ef7c64p-1022,-0x0.29eeb944a94e1p-1022};
double o=77;
TEST("R129_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bff0af1e3a2f1p+0)));
}
{
double a[]={-0x1.5314cc9013fe2p+1022,-0x1.f4d853007d01bp+1022};
double b[]={-0x1.143fd91ef7c64p-1022,-0x0.29eeb944a94e1p-1022};
double o=77;
TEST("R129_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2e6a80fae9f28p+1023)));
}
{
double a[]={-0x1.5314cc9013fe2p+1022,-0x1.f4d853007d01bp+1022};
double o=77;
TEST("R129_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2e6a80fae9f28p+1023)));
}
{
double a[]={-0x1.5314cc9013fe2p+1022,-0x1.f4d853007d01bp+1022};
double o=77;
TEST("R129_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a3f68fc8487fep+1023)));
}
{
double a[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double b[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double o=77;
TEST("R130_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double b[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double o=77;
TEST("R130_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double o=77;
TEST("R130_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.896bfc99085a4p+1023)));
}
{
double a[]={-0x1.409cbe79bbc2bp+1022,0x0.c55286fe5f4f9p-1022,0x1.c4380704fbff2p+703,0x1.6ef3ec1348492p+338,-0x1.f663bcb366ab6p-1021,-0x1.332aaba62ae33p+1023,0x1.74ba0a45c2169p+1022};
double o=77;
TEST("R130_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.0d68af380795bp-1,-0x0.3fdc0be484900p-1022,-0x1.92ee37ef4761dp-1021,0x1.cf827bed8f38bp-1022,0x1.064bd798a073ep-424,0x1.68eac0e54fff8p+0};
double b[]={-0x1.8528d53f27e0cp-1022,-0x1.ee39388d5b367p+1022,0x1.0ef8f1799bb6ap-1,0x1.657f0f00ae0a9p-1021,0x1.4d6b8ff8bbd6cp+1023,-0x1.d2a9c143ef125p+1022};
double o=77;
TEST("R131_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.48f55349c275ap+1023)));
}
{
double a[]={0x1.0d68af380795bp-1,-0x0.3fdc0be484900p-1022,-0x1.92ee37ef4761dp-1021,0x1.cf827bed8f38bp-1022,0x1.064bd798a073ep-424,0x1.68eac0e54fff8p+0};
double b[]={-0x1.8528d53f27e0cp-1022,-0x1.ee39388d5b367p+1022,0x1.0ef8f1799bb6ap-1,0x1.657f0f00ae0a9p-1021,0x1.4d6b8ff8bbd6cp+1023,-0x1.d2a9c143ef125p+1022};
double o=77;
TEST("R131_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.dc1b1d396ca1fp+1023)));
}
{
double a[]={0x1.0d68af380795bp-1,-0x0.3fdc0be484900p-1022,-0x1.92ee37ef4761dp-1021,0x1.cf827bed8f38bp-1022,0x1.064bd798a073ep-424,0x1.68eac0e54fff8p+0};
double o=77;
TEST("R131_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.813c48987f477p+0)));
}
{
double a[]={0x1.0d68af380795bp-1,-0x0.3fdc0be484900p-1022,-0x1.92ee37ef4761dp-1021,0x1.cf827bed8f38bp-1022,0x1.064bd798a073ep-424,0x1.68eac0e54fff8p+0};
double o=77;
TEST("R131_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ef9f188153ca6p+0)));
}
{
double a[]={-0x1.f7404bb1d551fp+0,-0x1.7ccefd7b4f60cp-1021,-0x1.bd8dc4ed8bbcap+0};
double b[]={0x1.36948d16b71c9p+1023,-0x0.d04d03b67cc5bp-1022,0x1.32324b1884740p-1022};
double o=77;
TEST("R132_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.f7404bb1d551fp+0,-0x1.7ccefd7b4f60cp-1021,-0x1.bd8dc4ed8bbcap+0};
double b[]={0x1.36948d16b71c9p+1023,-0x0.d04d03b67cc5bp-1022,0x1.32324b1884740p-1022};
double o=77;
TEST("R132_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.36948d16b71c9p+1023)));
}
{
double a[]={-0x1.f7404bb1d551fp+0,-0x1.7ccefd7b4f60cp-1021,-0x1.bd8dc4ed8bbcap+0};
double o=77;
TEST("R132_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5012a7be62d66p+1)));
}
{
double a[]={-0x1.f7404bb1d551fp+0,-0x1.7ccefd7b4f60cp-1021,-0x1.bd8dc4ed8bbcap+0};
double o=77;
TEST("R132_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.da67084fb0875p+1)));
}
{
double a[]={-0x1.8386a4b8e9247p+1022,-0x1.8386a4b8e9247p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R133_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.8386a4b8e9247p+1022,-0x1.8386a4b8e9247p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R133_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1205b0b8cc276p+1023)));
}
{
double a[]={-0x1.8386a4b8e9247p+1022,-0x1.8386a4b8e9247p+1022,0x1p+0};
double o=77;
TEST("R133_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1205b0b8cc276p+1023)));
}
{
double a[]={-0x1.8386a4b8e9247p+1022,-0x1.8386a4b8e9247p+1022,0x1p+0};
double o=77;
TEST("R133_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8386a4b8e9247p+1023)));
}
{
double a[]={-0x1.1a2244f2cc771p-1021,-0x1.130b1cc1a9f8ep+602,0x1.f52092478618bp-1021};
double b[]={-0x1.3698c393fdee2p+1023,0x0.159a08f003d82p-1022,0x1.17f89d09dfd96p-1022};
double o=77;
TEST("R134_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.564ddb6227ce7p+2)));
}
{
double a[]={-0x1.1a2244f2cc771p-1021,-0x1.130b1cc1a9f8ep+602,0x1.f52092478618bp-1021};
double b[]={-0x1.3698c393fdee2p+1023,0x0.159a08f003d82p-1022,0x1.17f89d09dfd96p-1022};
double o=77;
TEST("R134_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3698c393fdee2p+1023)));
}
{
double a[]={-0x1.1a2244f2cc771p-1021,-0x1.130b1cc1a9f8ep+602,0x1.f52092478618bp-1021};
double o=77;
TEST("R134_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.130b1cc1a9f8ep+602)));
}
{
double a[]={-0x1.1a2244f2cc771p-1021,-0x1.130b1cc1a9f8ep+602,0x1.f52092478618bp-1021};
double o=77;
TEST("R134_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.130b1cc1a9f8ep+602)));
}
{
double a[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double b[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double o=77;
TEST("R135_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.823923983606fp+2)));
}
{
double a[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double b[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double o=77;
TEST("R135_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double o=77;
TEST("R135_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3a70e5047e0cep+1)));
}
{
double a[]={0x1.d1a411af7b5c1p-1022,0x1.739e6b98aa6e6p+0,0x1.62216b216974fp-1,-0x1.451c6b0aafea5p-1022,0x1.a7c3b41982345p+0,-0x1.af1bb288bea80p-1};
double o=77;
TEST("R135_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.29002ba1d02c5p+2)));
}
{
double a[]={0x1.dae79de70c89fp-1021,0x1.ae3b95a5b9d2fp-1021,-0x1.c18fa77ef567dp+0,0x1.e47bf34a26198p-1022,0x1.fadb7848912f5p+1022};
double b[]={0x1.207a750ba2e6ap-1021,0x1.a9f6cde8fa2fdp+1023,-0x1.9eea49b951b39p+0,-0x1.daed5f91f89bap-85,-0x0.a74e69d234705p-1022};
double o=77;
TEST("R136_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.979c03d90c244p+3)));
}
{
double a[]={0x1.dae79de70c89fp-1021,0x1.ae3b95a5b9d2fp-1021,-0x1.c18fa77ef567dp+0,0x1.e47bf34a26198p-1022,0x1.fadb7848912f5p+1022};
double b[]={0x1.207a750ba2e6ap-1021,0x1.a9f6cde8fa2fdp+1023,-0x1.9eea49b951b39p+0,-0x1.daed5f91f89bap-85,-0x0.a74e69d234705p-1022};
double o=77;
TEST("R136_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.efa70f63e600ap+1023)));
}
{
double a[]={0x1.dae79de70c89fp-1021,0x1.ae3b95a5b9d2fp-1021,-0x1.c18fa77ef567dp+0,0x1.e47bf34a26198p-1022,0x1.fadb7848912f5p+1022};
double o=77;
TEST("R136_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fadb7848912f5p+1022)));
}
{
double a[]={0x1.dae79de70c89fp-1021,0x1.ae3b95a5b9d2fp-1021,-0x1.c18fa77ef567dp+0,0x1.e47bf34a26198p-1022,0x1.fadb7848912f5p+1022};
double o=77;
TEST("R136_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fadb7848912f5p+1022)));
}
{
double a[]={-0x1.ed465c12b056bp+0,-0x1.9bf620f77a774p+1023};
double b[]={-0x1.79e0d4234918bp-1022,0x0.4e585d66af324p-1022};
double o=77;
TEST("R137_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.f84cc3d1916e6p-1)));
}
{
double a[]={-0x1.ed465c12b056bp+0,-0x1.9bf620f77a774p+1023};
double b[]={-0x1.79e0d4234918bp-1022,0x0.4e585d66af324p-1022};
double o=77;
TEST("R137_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9bf620f77a774p+1023)));
}
{
double a[]={-0x1.ed465c12b056bp+0,-0x1.9bf620f77a774p+1023};
double o=77;
TEST("R137_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9bf620f77a774p+1023)));
}
{
double a[]={-0x1.ed465c12b056bp+0,-0x1.9bf620f77a774p+1023};
double o=77;
TEST("R137_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9bf620f77a774p+1023)));
}
{
double a[]={-0x1.66ce49d07a2cfp+1023,0x1.5700997f7f0dcp-1022,0x1.482595c39c934p-1022,0x1.de71560e0767ep-1,-0x1.99fbacdfdcbfcp-1022,0x1.326b65a1b757ap+0,0x0.45a4e17cab24fp-1022};
double b[]={0x1.4c06cf656f8cdp-1022,-0x1.944f40d7c579dp+1023,0x1.d5137c6bf36e5p-1,0x1.b0ac3e94bda57p+1023,-0x1.75002753adf6dp-1,0x1.f4b1704902120p+493,-0x0.c8f187783725fp-1022};
double o=77;
TEST("R138_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.94509529765c2p+1023)));
}
{
double a[]={-0x1.66ce49d07a2cfp+1023,0x1.5700997f7f0dcp-1022,0x1.482595c39c934p-1022,0x1.de71560e0767ep-1,-0x1.99fbacdfdcbfcp-1022,0x1.326b65a1b757ap+0,0x0.45a4e17cab24fp-1022};
double b[]={0x1.4c06cf656f8cdp-1022,-0x1.944f40d7c579dp+1023,0x1.d5137c6bf36e5p-1,0x1.b0ac3e94bda57p+1023,-0x1.75002753adf6dp-1,0x1.f4b1704902120p+493,-0x0.c8f187783725fp-1022};
double o=77;
TEST("R138_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.66ce49d07a2cfp+1023,0x1.5700997f7f0dcp-1022,0x1.482595c39c934p-1022,0x1.de71560e0767ep-1,-0x1.99fbacdfdcbfcp-1022,0x1.326b65a1b757ap+0,0x0.45a4e17cab24fp-1022};
double o=77;
TEST("R138_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.66ce49d07a2cfp+1023)));
}
{
double a[]={-0x1.66ce49d07a2cfp+1023,0x1.5700997f7f0dcp-1022,0x1.482595c39c934p-1022,0x1.de71560e0767ep-1,-0x1.99fbacdfdcbfcp-1022,0x1.326b65a1b757ap+0,0x0.45a4e17cab24fp-1022};
double o=77;
TEST("R138_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.66ce49d07a2cfp+1023)));
}
{
double a[]={-0x1.5bd9885f38042p+0,0x0.9e01127e5d174p-1022,-0x1.88b5121912278p-1,0x1.c4a66eed27de0p+0,0x1.0b92f36231b18p+1022,-0x1.72850fca870fep-101,-0x1.15e167e1efaf5p+0};
double b[]={0x1.6d2b7fb8908b0p+1022,0x1.3be91ece35bb3p+1022,0x1.65f294bc06f32p+0,0x1.38ae32d6696dep+1022,-0x1.dd48f386cedc7p-1022,0x1.2578735fd3fbbp-1022,-0x1.c161518b1b810p+1022};
double o=77;
TEST("R139_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.103c48e6d0e9cp+1023)));
}
{
double a[]={-0x1.5bd9885f38042p+0,0x0.9e01127e5d174p-1022,-0x1.88b5121912278p-1,0x1.c4a66eed27de0p+0,0x1.0b92f36231b18p+1022,-0x1.72850fca870fep-101,-0x1.15e167e1efaf5p+0};
double b[]={0x1.6d2b7fb8908b0p+1022,0x1.3be91ece35bb3p+1022,0x1.65f294bc06f32p+0,0x1.38ae32d6696dep+1022,-0x1.dd48f386cedc7p-1022,0x1.2578735fd3fbbp-1022,-0x1.c161518b1b810p+1022};
double o=77;
TEST("R139_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.84bbddffe3e58p+1023)));
}
{
double a[]={-0x1.5bd9885f38042p+0,0x0.9e01127e5d174p-1022,-0x1.88b5121912278p-1,0x1.c4a66eed27de0p+0,0x1.0b92f36231b18p+1022,-0x1.72850fca870fep-101,-0x1.15e167e1efaf5p+0};
double o=77;
TEST("R139_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0b92f36231b18p+1022)));
}
{
double a[]={-0x1.5bd9885f38042p+0,0x0.9e01127e5d174p-1022,-0x1.88b5121912278p-1,0x1.c4a66eed27de0p+0,0x1.0b92f36231b18p+1022,-0x1.72850fca870fep-101,-0x1.15e167e1efaf5p+0};
double o=77;
TEST("R139_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0b92f36231b18p+1022)));
}
{
double a[]={0x1.a1ba9c76b538bp-1021,0x1.a1ba9c76b538bp-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R140_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.a1ba9c76b538bp-1021,0x1.a1ba9c76b538bp-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R140_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.a1ba9c76b538bp-1021,0x1.a1ba9c76b538bp-1021,0x1p+0};
double o=77;
TEST("R140_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.a1ba9c76b538bp-1021,0x1.a1ba9c76b538bp-1021,0x1p+0};
double o=77;
TEST("R140_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.8c6728fff3c2ep-1021};
double b[]={0x1.90e72bc4dabf2p-1022};
double o=77;
TEST("R141_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.8c6728fff3c2ep-1021};
double b[]={0x1.90e72bc4dabf2p-1022};
double o=77;
TEST("R141_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.87e7263b0cc6ap-1022)));
}
{
double a[]={0x1.8c6728fff3c2ep-1021};
double o=77;
TEST("R141_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8c6728fff3c2ep-1021)));
}
{
double a[]={0x1.8c6728fff3c2ep-1021};
double o=77;
TEST("R141_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8c6728fff3c2ep-1021)));
}
{
double a[]={-0x1.07cb39d0b8ef7p+0,0x0.7da28c32a9ffcp-1022,-0x1.ca39e043aa0b8p-1022};
double b[]={-0x1.aaefa95ccedabp+0,0x0.c304da3ec869dp-1022,-0x1.a4a6b7bfbb4f2p-1022};
double o=77;
TEST("R142_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b7ef237518f59p+0)));
}
{
double a[]={-0x1.07cb39d0b8ef7p+0,0x0.7da28c32a9ffcp-1022,-0x1.ca39e043aa0b8p-1022};
double b[]={-0x1.aaefa95ccedabp+0,0x0.c304da3ec869dp-1022,-0x1.a4a6b7bfbb4f2p-1022};
double o=77;
TEST("R142_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4648df182bd68p-1)));
}
{
double a[]={-0x1.07cb39d0b8ef7p+0,0x0.7da28c32a9ffcp-1022,-0x1.ca39e043aa0b8p-1022};
double o=77;
TEST("R142_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.07cb39d0b8ef7p+0)));
}
{
double a[]={-0x1.07cb39d0b8ef7p+0,0x0.7da28c32a9ffcp-1022,-0x1.ca39e043aa0b8p-1022};
double o=77;
TEST("R142_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.07cb39d0b8ef7p+0)));
}
{
double a[]={0x1.d3aa955f64fe9p-1022,0x1.bae3a67573f63p-1005,0x1.6fbb9e6534719p+0,0x0.91078172452eep-1022,0x1.d7d0b196d2a80p-1021};
double b[]={-0x1.225332e8c069ep-1022,0x1.87f4a2d36b2d6p-476,-0x0.5222847972e38p-1022,0x1.aa7e6b0aefa47p+0,0x1.fbbfa55fcc4bap-460};
double o=77;
TEST("R143_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.7ba26dcb8be75p-1022)));
}
{
double a[]={0x1.d3aa955f64fe9p-1022,0x1.bae3a67573f63p-1005,0x1.6fbb9e6534719p+0,0x0.91078172452eep-1022,0x1.d7d0b196d2a80p-1021};
double b[]={-0x1.225332e8c069ep-1022,0x1.87f4a2d36b2d6p-476,-0x0.5222847972e38p-1022,0x1.aa7e6b0aefa47p+0,0x1.fbbfa55fcc4bap-460};
double o=77;
TEST("R143_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1991ab5cc4cbfp+1)));
}
{
double a[]={0x1.d3aa955f64fe9p-1022,0x1.bae3a67573f63p-1005,0x1.6fbb9e6534719p+0,0x0.91078172452eep-1022,0x1.d7d0b196d2a80p-1021};
double o=77;
TEST("R143_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fbb9e6534719p+0)));
}
{
double a[]={0x1.d3aa955f64fe9p-1022,0x1.bae3a67573f63p-1005,0x1.6fbb9e6534719p+0,0x0.91078172452eep-1022,0x1.d7d0b196d2a80p-1021};
double o=77;
TEST("R143_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fbb9e6534719p+0)));
}
{
double a[]={-0x1.34f0321481a67p+1022,-0x1.317b2655aa3e8p-1,-0x1.f44f2c9c26fc8p-1021,-0x1.1521b5928b3e8p-1022,-0x1.79d7e4ed77baap-64,-0x1.87ed8242da33dp-1021};
double b[]={-0x1.73ba7782f876cp-1,-0x1.b69c595ba60f2p-1021,0x1.f7823531b8aedp+0,-0x1.9b8a292c32830p-1022,-0x1.44bbab46f9e4fp+885,0x1.9e45c2426c171p+0};
double o=77;
TEST("R144_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c0991f51cfe36p+1021)));
}
{
double a[]={-0x1.34f0321481a67p+1022,-0x1.317b2655aa3e8p-1,-0x1.f44f2c9c26fc8p-1021,-0x1.1521b5928b3e8p-1022,-0x1.79d7e4ed77baap-64,-0x1.87ed8242da33dp-1021};
double b[]={-0x1.73ba7782f876cp-1,-0x1.b69c595ba60f2p-1021,0x1.f7823531b8aedp+0,-0x1.9b8a292c32830p-1022,-0x1.44bbab46f9e4fp+885,0x1.9e45c2426c171p+0};
double o=77;
TEST("R144_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.34f0321481a67p+1022)));
}
{
double a[]={-0x1.34f0321481a67p+1022,-0x1.317b2655aa3e8p-1,-0x1.f44f2c9c26fc8p-1021,-0x1.1521b5928b3e8p-1022,-0x1.79d7e4ed77baap-64,-0x1.87ed8242da33dp-1021};
double o=77;
TEST("R144_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.34f0321481a67p+1022)));
}
{
double a[]={-0x1.34f0321481a67p+1022,-0x1.317b2655aa3e8p-1,-0x1.f44f2c9c26fc8p-1021,-0x1.1521b5928b3e8p-1022,-0x1.79d7e4ed77baap-64,-0x1.87ed8242da33dp-1021};
double o=77;
TEST("R144_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.34f0321481a67p+1022)));
}
{
double a[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double b[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double o=77;
TEST("R145_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double b[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double o=77;
TEST("R145_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double o=77;
TEST("R145_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ce6fc3441ea24p+1023)));
}
{
double a[]={-0x0.a5031a6cd9ea9p-1022,-0x1.63af2b51c2a4cp+1023,0x1.1c416b5696d2cp+1022,0x1.031b2bf8d791cp+1023,0x1.e329192b3b691p+0,-0x1.b90cfbfc21eaap-1021,-0x0.a5543828cca1bp-1022,-0x1.3f18e573a48cap-1021};
double o=77;
TEST("R145_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.fa01cc3b404d7p-1022,0x1.6aa3c8656263ep+1023,-0x1.d991b185394ccp+1022,-0x1.d64a61775bbc7p-1022,-0x1.d8b2afff5b318p-1,0x0.480058f4218c6p-1022,0x1.d0b0efed28278p+0,-0x1.f994cd17bdcd2p+1023};
double b[]={-0x0.b03ba1375cf47p-1022,-0x1.a25e8982c4639p-1,0x1.e890a5015d793p+1022,-0x1.dc6ca9942fa2ap+0,0x1.702b76d66756dp+0,-0x0.9ea64be4298cfp-1022,-0x1.67782dfaffd0bp-1,-0x1.f7f0feb005c44p-787};
double o=77;
TEST("R146_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.fa01cc3b404d7p-1022,0x1.6aa3c8656263ep+1023,-0x1.d991b185394ccp+1022,-0x1.d64a61775bbc7p-1022,-0x1.d8b2afff5b318p-1,0x0.480058f4218c6p-1022,0x1.d0b0efed28278p+0,-0x1.f994cd17bdcd2p+1023};
double b[]={-0x0.b03ba1375cf47p-1022,-0x1.a25e8982c4639p-1,0x1.e890a5015d793p+1022,-0x1.dc6ca9942fa2ap+0,0x1.702b76d66756dp+0,-0x0.9ea64be4298cfp-1022,-0x1.67782dfaffd0bp-1,-0x1.f7f0feb005c44p-787};
double o=77;
TEST("R146_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.fa01cc3b404d7p-1022,0x1.6aa3c8656263ep+1023,-0x1.d991b185394ccp+1022,-0x1.d64a61775bbc7p-1022,-0x1.d8b2afff5b318p-1,0x0.480058f4218c6p-1022,0x1.d0b0efed28278p+0,-0x1.f994cd17bdcd2p+1023};
double o=77;
TEST("R146_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.fa01cc3b404d7p-1022,0x1.6aa3c8656263ep+1023,-0x1.d991b185394ccp+1022,-0x1.d64a61775bbc7p-1022,-0x1.d8b2afff5b318p-1,0x0.480058f4218c6p-1022,0x1.d0b0efed28278p+0,-0x1.f994cd17bdcd2p+1023};
double o=77;
TEST("R146_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.316420ac41990p+0,-0x1.316420ac41990p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R147_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.316420ac41990p+0,-0x1.316420ac41990p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R147_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.19c7a28a6dd47p+1)));
}
{
double a[]={-0x1.316420ac41990p+0,-0x1.316420ac41990p+0,0x1p+0};
double o=77;
TEST("R147_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f60f2a1b092e9p+0)));
}
{
double a[]={-0x1.316420ac41990p+0,-0x1.316420ac41990p+0,0x1p+0};
double o=77;
TEST("R147_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b16420ac41990p+1)));
}
{
double a[]={0x1.be4032aff7a72p+1022};
double b[]={0x1.b39a9ec674f86p+0};
double o=77;
TEST("R148_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7baa4ec28840fp+1023)));
}
{
double a[]={0x1.be4032aff7a72p+1022};
double b[]={0x1.b39a9ec674f86p+0};
double o=77;
TEST("R148_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.be4032aff7a72p+1022)));
}
{
double a[]={0x1.be4032aff7a72p+1022};
double o=77;
TEST("R148_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.be4032aff7a72p+1022)));
}
{
double a[]={0x1.be4032aff7a72p+1022};
double o=77;
TEST("R148_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.be4032aff7a72p+1022)));
}
{
double a[]={-0x1.8938133d45ad4p+719,-0x1.3e748492c389fp-1,-0x1.924cfe9ebeb6fp+1023,-0x0.e3a2821331b94p-1022,0x1.dc132f9829a74p-865,-0x0.bbe234876f94bp-1022};
double b[]={-0x1.05fcb04da176ep-652,-0x1.5368ac23efab8p+164,-0x1.e23f7e36a020bp-1,-0x1.fef2d30e090d5p+1022,-0x1.205765fac6892p+1022,0x1.521c7b83af93bp-1};
double o=77;
TEST("R149_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7aec5f58a4ac6p+1023)));
}
{
double a[]={-0x1.8938133d45ad4p+719,-0x1.3e748492c389fp-1,-0x1.924cfe9ebeb6fp+1023,-0x0.e3a2821331b94p-1022,0x1.dc132f9829a74p-865,-0x0.bbe234876f94bp-1022};
double b[]={-0x1.05fcb04da176ep-652,-0x1.5368ac23efab8p+164,-0x1.e23f7e36a020bp-1,-0x1.fef2d30e090d5p+1022,-0x1.205765fac6892p+1022,0x1.521c7b83af93bp-1};
double o=77;
TEST("R149_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f1e4cd412cc98p+1023)));
}
{
double a[]={-0x1.8938133d45ad4p+719,-0x1.3e748492c389fp-1,-0x1.924cfe9ebeb6fp+1023,-0x0.e3a2821331b94p-1022,0x1.dc132f9829a74p-865,-0x0.bbe234876f94bp-1022};
double o=77;
TEST("R149_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.924cfe9ebeb6fp+1023)));
}
{
double a[]={-0x1.8938133d45ad4p+719,-0x1.3e748492c389fp-1,-0x1.924cfe9ebeb6fp+1023,-0x0.e3a2821331b94p-1022,0x1.dc132f9829a74p-865,-0x0.bbe234876f94bp-1022};
double o=77;
TEST("R149_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.924cfe9ebeb6fp+1023)));
}
{
double a[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double b[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double o=77;
TEST("R150_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double b[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double o=77;
TEST("R150_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double o=77;
TEST("R150_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8f8c9719bfc7cp+1023)));
}
{
double a[]={-0x1.8f8c9719bfc7cp+1023,-0x1.55f8f81354555p+0,-0x1.e0f27cb283201p+0,0x1.b512c11dbbd86p+0,-0x1.7af4231d5a42cp+0,0x1.29726963f84d8p+0};
double o=77;
TEST("R150_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8f8c9719bfc7cp+1023)));
}
{
double a[]={0x1.6b9a5c0aa11fdp+1023,-0x1.23a34a66c2f55p+0,-0x1.efea0e04e0b1fp+1023};
double b[]={0x1.9ab8c2dfe21bep-1021,0x1.30045c5c1236dp-1,0x1.94914e9e5ff3fp+1022};
double o=77;
TEST("R151_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.6b9a5c0aa11fdp+1023,-0x1.23a34a66c2f55p+0,-0x1.efea0e04e0b1fp+1023};
double b[]={0x1.9ab8c2dfe21bep-1021,0x1.30045c5c1236dp-1,0x1.94914e9e5ff3fp+1022};
double o=77;
TEST("R151_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.6b9a5c0aa11fdp+1023,-0x1.23a34a66c2f55p+0,-0x1.efea0e04e0b1fp+1023};
double o=77;
TEST("R151_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.6b9a5c0aa11fdp+1023,-0x1.23a34a66c2f55p+0,-0x1.efea0e04e0b1fp+1023};
double o=77;
TEST("R151_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.fbac1232c2bd9p+1023,0x0.e1ff31f4bf417p-1022,-0x1.5417036aad792p+129,-0x1.d4c137f64c9fbp+0};
double b[]={-0x1.9ea441b94cb2ep-1021,-0x0.0dd8e8aa45685p-1022,0x1.c51923c6094e3p-1,-0x1.924f5e1237eb2p+0};
double o=77;
TEST("R152_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.2cf70f68ab019p+129)));
}
{
double a[]={0x1.fbac1232c2bd9p+1023,0x0.e1ff31f4bf417p-1022,-0x1.5417036aad792p+129,-0x1.d4c137f64c9fbp+0};
double b[]={-0x1.9ea441b94cb2ep-1021,-0x0.0dd8e8aa45685p-1022,0x1.c51923c6094e3p-1,-0x1.924f5e1237eb2p+0};
double o=77;
TEST("R152_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fbac1232c2bd9p+1023)));
}
{
double a[]={0x1.fbac1232c2bd9p+1023,0x0.e1ff31f4bf417p-1022,-0x1.5417036aad792p+129,-0x1.d4c137f64c9fbp+0};
double o=77;
TEST("R152_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fbac1232c2bd9p+1023)));
}
{
double a[]={0x1.fbac1232c2bd9p+1023,0x0.e1ff31f4bf417p-1022,-0x1.5417036aad792p+129,-0x1.d4c137f64c9fbp+0};
double o=77;
TEST("R152_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fbac1232c2bd9p+1023)));
}
{
double a[]={0x1.2e6e5e763bf74p-1022,-0x1.3c9e0546df798p+1023,0x0.85b7bdda09f84p-1022,0x1.e5152b56ac361p+1022,0x1.dd0f7b3b95431p-1022,-0x1.0a06cfaa67122p-1,0x1.05c6c70463c3ep+1023};
double b[]={-0x1.824a918bfbc21p+624,0x0.4ac6ce62f6204p-1022,-0x1.75267986d0056p+492,0x1.739ac4e1362a7p-1,0x1.5966dc2861413p+1023,0x1.aabc39e03db40p-1,-0x1.5fcba8d370a64p-1022};
double o=77;
TEST("R153_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.601178ccd0912p+1022)));
}
{
double a[]={0x1.2e6e5e763bf74p-1022,-0x1.3c9e0546df798p+1023,0x0.85b7bdda09f84p-1022,0x1.e5152b56ac361p+1022,0x1.dd0f7b3b95431p-1022,-0x1.0a06cfaa67122p-1,0x1.05c6c70463c3ep+1023};
double b[]={-0x1.824a918bfbc21p+624,0x0.4ac6ce62f6204p-1022,-0x1.75267986d0056p+492,0x1.739ac4e1362a7p-1,0x1.5966dc2861413p+1023,0x1.aabc39e03db40p-1,-0x1.5fcba8d370a64p-1022};
double o=77;
TEST("R153_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2e6e5e763bf74p-1022,-0x1.3c9e0546df798p+1023,0x0.85b7bdda09f84p-1022,0x1.e5152b56ac361p+1022,0x1.dd0f7b3b95431p-1022,-0x1.0a06cfaa67122p-1,0x1.05c6c70463c3ep+1023};
double o=77;
TEST("R153_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.dd12f9e909cc5p+1023)));
}
{
double a[]={0x1.2e6e5e763bf74p-1022,-0x1.3c9e0546df798p+1023,0x0.85b7bdda09f84p-1022,0x1.e5152b56ac361p+1022,0x1.dd0f7b3b95431p-1022,-0x1.0a06cfaa67122p-1,0x1.05c6c70463c3ep+1023};
double o=77;
TEST("R153_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.f209f244158acp+332,-0x1.f209f244158acp+332,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R154_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.f209f244158acp+332,-0x1.f209f244158acp+332,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R154_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.602aa9967b59bp+333)));
}
{
double a[]={-0x1.f209f244158acp+332,-0x1.f209f244158acp+332,0x1p+0};
double o=77;
TEST("R154_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.602aa9967b59bp+333)));
}
{
double a[]={-0x1.f209f244158acp+332,-0x1.f209f244158acp+332,0x1p+0};
double o=77;
TEST("R154_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f209f244158acp+333)));
}
{
double a[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double b[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double o=77;
TEST("R155_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double b[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double o=77;
TEST("R155_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double o=77;
TEST("R155_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4c9b665b06227p+1022)));
}
{
double a[]={0x1.4c9b665b06227p+1022,0x1.6fd38d2160249p-1021};
double o=77;
TEST("R155_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4c9b665b06227p+1022)));
}
{
double a[]={-0x1.ec53e3140b1d9p+1023,-0x1.5ebeed84a4140p+1023,-0x1.0a9c0b19e279fp-261};
double b[]={0x1.1b6e7468b8a8fp-1,0x1.820765d3520ecp+0,0x1.dc221646e6adap+341};
double o=77;
TEST("R156_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ec53e3140b1d9p+1023,-0x1.5ebeed84a4140p+1023,-0x1.0a9c0b19e279fp-261};
double b[]={0x1.1b6e7468b8a8fp-1,0x1.820765d3520ecp+0,0x1.dc221646e6adap+341};
double o=77;
TEST("R156_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ec53e3140b1d9p+1023,-0x1.5ebeed84a4140p+1023,-0x1.0a9c0b19e279fp-261};
double o=77;
TEST("R156_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ec53e3140b1d9p+1023,-0x1.5ebeed84a4140p+1023,-0x1.0a9c0b19e279fp-261};
double o=77;
TEST("R156_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12dc1e5767ca8p+1022};
double b[]={0x1.1737836d54619p-414};
double o=77;
TEST("R157_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2bc97f77ccbdap+608)));
}
{
double a[]={0x1.12dc1e5767ca8p+1022};
double b[]={0x1.1737836d54619p-414};
double o=77;
TEST("R157_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.12dc1e5767ca8p+1022)));
}
{
double a[]={0x1.12dc1e5767ca8p+1022};
double o=77;
TEST("R157_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.12dc1e5767ca8p+1022)));
}
{
double a[]={0x1.12dc1e5767ca8p+1022};
double o=77;
TEST("R157_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.12dc1e5767ca8p+1022)));
}
{
double a[]={0x0.b2577a150a5f3p-1022,-0x1.434e07a84a798p-1021,0x1.2a4a9ebedfa70p+1022,0x1.0768fe847bce7p+1023};
double b[]={-0x1.ed7ab1460baf2p+0,0x1.1b2d051d56a37p-1,0x1.9cf58e1a7f28ep-1022,0x1.7e05cf859190dp+1022};
double o=77;
TEST("R158_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.b2577a150a5f3p-1022,-0x1.434e07a84a798p-1021,0x1.2a4a9ebedfa70p+1022,0x1.0768fe847bce7p+1023};
double b[]={-0x1.ed7ab1460baf2p+0,0x1.1b2d051d56a37p-1,0x1.9cf58e1a7f28ep-1022,0x1.7e05cf859190dp+1022};
double o=77;
TEST("R158_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4b9409319d0a0p+1022)));
}
{
double a[]={0x0.b2577a150a5f3p-1022,-0x1.434e07a84a798p-1021,0x1.2a4a9ebedfa70p+1022,0x1.0768fe847bce7p+1023};
double o=77;
TEST("R158_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2eb4124db9fe4p+1023)));
}
{
double a[]={0x0.b2577a150a5f3p-1022,-0x1.434e07a84a798p-1021,0x1.2a4a9ebedfa70p+1022,0x1.0768fe847bce7p+1023};
double o=77;
TEST("R158_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9c8e4de3eba1fp+1023)));
}
{
double a[]={0x1.d092aff5c78acp+0,0x1.5b6c72e431272p+1023,-0x1.4daee888ac4f8p+1022,0x1.b505a15847744p-1021};
double b[]={0x1.721937421cc6ap-950,-0x1.e09fa6aa5e05dp-1021,0x1.f68f386242329p-1021,-0x1.c28fc396f2e98p-1022};
double o=77;
TEST("R159_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.e9e5eb86ef16fp+3)));
}
{
double a[]={0x1.d092aff5c78acp+0,0x1.5b6c72e431272p+1023,-0x1.4daee888ac4f8p+1022,0x1.b505a15847744p-1021};
double b[]={0x1.721937421cc6ap-950,-0x1.e09fa6aa5e05dp-1021,0x1.f68f386242329p-1021,-0x1.c28fc396f2e98p-1022};
double o=77;
TEST("R159_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.816870ad42983p+1023)));
}
{
double a[]={0x1.d092aff5c78acp+0,0x1.5b6c72e431272p+1023,-0x1.4daee888ac4f8p+1022,0x1.b505a15847744p-1021};
double o=77;
TEST("R159_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.816870ad42983p+1023)));
}
{
double a[]={0x1.d092aff5c78acp+0,0x1.5b6c72e431272p+1023,-0x1.4daee888ac4f8p+1022,0x1.b505a15847744p-1021};
double o=77;
TEST("R159_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.baae4cd8901d2p+1022};
double b[]={-0x1.baae4cd8901d2p+1022};
double o=77;
TEST("R160_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.baae4cd8901d2p+1022};
double b[]={-0x1.baae4cd8901d2p+1022};
double o=77;
TEST("R160_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.baae4cd8901d2p+1022};
double o=77;
TEST("R160_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.baae4cd8901d2p+1022)));
}
{
double a[]={-0x1.baae4cd8901d2p+1022};
double o=77;
TEST("R160_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.baae4cd8901d2p+1022)));
}
{
double a[]={-0x1.cfdf2ad668d1cp+1023,-0x1.cfdf2ad668d1cp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R161_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.cfdf2ad668d1cp+1023,-0x1.cfdf2ad668d1cp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R161_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.cfdf2ad668d1cp+1023,-0x1.cfdf2ad668d1cp+1023,0x1p+0};
double o=77;
TEST("R161_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.cfdf2ad668d1cp+1023,-0x1.cfdf2ad668d1cp+1023,0x1p+0};
double o=77;
TEST("R161_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.b179746f0da41p+0,-0x0.1ae4212dd24a8p-1022,-0x1.915523bdc1dd6p+1023};
double b[]={0x1.027282e8becaep+0,-0x1.a33e3d9cd0d1cp-1021,0x1.5cfa502fdc00cp-1022};
double o=77;
TEST("R162_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.7ef3a6fe21a30p+2)));
}
{
double a[]={-0x1.b179746f0da41p+0,-0x0.1ae4212dd24a8p-1022,-0x1.915523bdc1dd6p+1023};
double b[]={0x1.027282e8becaep+0,-0x1.a33e3d9cd0d1cp-1021,0x1.5cfa502fdc00cp-1022};
double o=77;
TEST("R162_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.915523bdc1dd6p+1023)));
}
{
double a[]={-0x1.b179746f0da41p+0,-0x0.1ae4212dd24a8p-1022,-0x1.915523bdc1dd6p+1023};
double o=77;
TEST("R162_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.915523bdc1dd6p+1023)));
}
{
double a[]={-0x1.b179746f0da41p+0,-0x0.1ae4212dd24a8p-1022,-0x1.915523bdc1dd6p+1023};
double o=77;
TEST("R162_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.915523bdc1dd6p+1023)));
}
{
double a[]={0x1.86f144204ccf2p+44,-0x1.dcb697568bebcp-1022,0x1.e08b350bd1c3bp+113,-0x1.c334f2464bd6ep+0};
double b[]={0x1.1db4b916696fdp+1022,-0x1.742ab64f40ec3p+0,0x1.13c43957fa43bp-1022,-0x1.789ca5c965b18p+1022};
double o=77;
TEST("R163_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.86f144204ccf2p+44,-0x1.dcb697568bebcp-1022,0x1.e08b350bd1c3bp+113,-0x1.c334f2464bd6ep+0};
double b[]={0x1.1db4b916696fdp+1022,-0x1.742ab64f40ec3p+0,0x1.13c43957fa43bp-1022,-0x1.789ca5c965b18p+1022};
double o=77;
TEST("R163_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d8b861041d8c2p+1022)));
}
{
double a[]={0x1.86f144204ccf2p+44,-0x1.dcb697568bebcp-1022,0x1.e08b350bd1c3bp+113,-0x1.c334f2464bd6ep+0};
double o=77;
TEST("R163_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e08b350bd1c3bp+113)));
}
{
double a[]={0x1.86f144204ccf2p+44,-0x1.dcb697568bebcp-1022,0x1.e08b350bd1c3bp+113,-0x1.c334f2464bd6ep+0};
double o=77;
TEST("R163_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e08b350bd1c3bp+113)));
}
{
double a[]={0x1.8efdefb330670p-1,0x1.273b79e79d6ffp-284,-0x1.5b003239d1862p+0,-0x1.7e58a8a044ca6p+1022};
double b[]={0x0.a70db364cdf1fp-1022,-0x1.9ccc3b3da2c2fp+1023,-0x1.64a4919a9d19ep-160,0x1.05a416ae4a2cap-1};
double o=77;
TEST("R164_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.86c576975a571p+1021)));
}
{
double a[]={0x1.8efdefb330670p-1,0x1.273b79e79d6ffp-284,-0x1.5b003239d1862p+0,-0x1.7e58a8a044ca6p+1022};
double b[]={0x0.a70db364cdf1fp-1022,-0x1.9ccc3b3da2c2fp+1023,-0x1.64a4919a9d19ep-160,0x1.05a416ae4a2cap-1};
double o=77;
TEST("R164_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c6eaab69ed678p+1023)));
}
{
double a[]={0x1.8efdefb330670p-1,0x1.273b79e79d6ffp-284,-0x1.5b003239d1862p+0,-0x1.7e58a8a044ca6p+1022};
double o=77;
TEST("R164_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7e58a8a044ca6p+1022)));
}
{
double a[]={0x1.8efdefb330670p-1,0x1.273b79e79d6ffp-284,-0x1.5b003239d1862p+0,-0x1.7e58a8a044ca6p+1022};
double o=77;
TEST("R164_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7e58a8a044ca6p+1022)));
}
{
double a[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double b[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double o=77;
TEST("R165_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double b[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double o=77;
TEST("R165_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double o=77;
TEST("R165_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.742642ac96ac6p+1022)));
}
{
double a[]={0x1.bd7bea0f8ee4ep-1022,0x1.02c9dc14781c8p+0,-0x1.ee2e001ac7eeap+498,0x1.aebf14ffbbcd6p+709,0x0.08e3d840d5d4fp-1022,0x1.742642ac96ac6p+1022};
double o=77;
TEST("R165_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.742642ac96ac6p+1022)));
}
{
double a[]={-0x1.0c3944230e557p+1022,0x0.333b5ea0b5de9p-1022,0x1.ca5c859f4d28bp-1022,-0x0.9b8d3da6f2ff2p-1022,-0x1.258b417f05b08p+723,-0x1.a59ce99b7e101p-1022,-0x1.8c8497842c26ep+1023,0x1.e996fc879d9a5p+1023};
double b[]={-0x1.57f0404cd9c00p+0,0x1.449d9e40574a9p-1022,0x1.6397fb64c8e44p+1023,0x1.1aa1d7e3a1238p+1023,-0x1.1c4f3e44d299cp+0,-0x1.b535abc268ba1p-1,-0x1.34b61a3023a5ep+1023,0x1.a37257c7ba966p-1};
double o=77;
TEST("R166_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0c3944230e557p+1022,0x0.333b5ea0b5de9p-1022,0x1.ca5c859f4d28bp-1022,-0x0.9b8d3da6f2ff2p-1022,-0x1.258b417f05b08p+723,-0x1.a59ce99b7e101p-1022,-0x1.8c8497842c26ep+1023,0x1.e996fc879d9a5p+1023};
double b[]={-0x1.57f0404cd9c00p+0,0x1.449d9e40574a9p-1022,0x1.6397fb64c8e44p+1023,0x1.1aa1d7e3a1238p+1023,-0x1.1c4f3e44d299cp+0,-0x1.b535abc268ba1p-1,-0x1.34b61a3023a5ep+1023,0x1.a37257c7ba966p-1};
double o=77;
TEST("R166_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0c3944230e557p+1022,0x0.333b5ea0b5de9p-1022,0x1.ca5c859f4d28bp-1022,-0x0.9b8d3da6f2ff2p-1022,-0x1.258b417f05b08p+723,-0x1.a59ce99b7e101p-1022,-0x1.8c8497842c26ep+1023,0x1.e996fc879d9a5p+1023};
double o=77;
TEST("R166_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0c3944230e557p+1022,0x0.333b5ea0b5de9p-1022,0x1.ca5c859f4d28bp-1022,-0x0.9b8d3da6f2ff2p-1022,-0x1.258b417f05b08p+723,-0x1.a59ce99b7e101p-1022,-0x1.8c8497842c26ep+1023,0x1.e996fc879d9a5p+1023};
double o=77;
TEST("R166_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.27f29b06f0fc5p+1022,-0x1.9445d7ae03852p-1021,0x1.a3cbb1c3b5680p+882,0x1.9bab17b31d9f8p-1021,0x1.400e1f7b57d6fp-257,-0x1.6150ef1a76bc2p-1021,-0x1.98ff2cd41fc74p-1};
double b[]={-0x1.3921e56d8894cp+0,-0x1.bcc4213cd20f6p-1,0x0.e099f2162715cp-1022,0x1.25a666b7eebeep+1022,-0x0.e9bc453107f86p-1022,-0x1.14c77a0a6b5b0p+0,-0x1.3a8816628f8dap-1021};
double o=77;
TEST("R167_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.69fecf0c1d67ap+1022)));
}
{
double a[]={0x1.27f29b06f0fc5p+1022,-0x1.9445d7ae03852p-1021,0x1.a3cbb1c3b5680p+882,0x1.9bab17b31d9f8p-1021,0x1.400e1f7b57d6fp-257,-0x1.6150ef1a76bc2p-1021,-0x1.98ff2cd41fc74p-1};
double b[]={-0x1.3921e56d8894cp+0,-0x1.bcc4213cd20f6p-1,0x0.e099f2162715cp-1022,0x1.25a666b7eebeep+1022,-0x0.e9bc453107f86p-1022,-0x1.14c77a0a6b5b0p+0,-0x1.3a8816628f8dap-1021};
double o=77;
TEST("R167_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a0e96438168fcp+1022)));
}
{
double a[]={0x1.27f29b06f0fc5p+1022,-0x1.9445d7ae03852p-1021,0x1.a3cbb1c3b5680p+882,0x1.9bab17b31d9f8p-1021,0x1.400e1f7b57d6fp-257,-0x1.6150ef1a76bc2p-1021,-0x1.98ff2cd41fc74p-1};
double o=77;
TEST("R167_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.27f29b06f0fc5p+1022)));
}
{
double a[]={0x1.27f29b06f0fc5p+1022,-0x1.9445d7ae03852p-1021,0x1.a3cbb1c3b5680p+882,0x1.9bab17b31d9f8p-1021,0x1.400e1f7b57d6fp-257,-0x1.6150ef1a76bc2p-1021,-0x1.98ff2cd41fc74p-1};
double o=77;
TEST("R167_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.27f29b06f0fc5p+1022)));
}
{
double a[]={-0x1.9dbe9c8516cd3p+0,-0x1.9dbe9c8516cd3p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R168_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9dbe9c8516cd3p+0,-0x1.9dbe9c8516cd3p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R168_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5809095c0ebbcp+1)));
}
{
double a[]={-0x1.9dbe9c8516cd3p+0,-0x1.9dbe9c8516cd3p+0,0x1p+0};
double o=77;
TEST("R168_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3f5656d019576p+1)));
}
{
double a[]={-0x1.9dbe9c8516cd3p+0,-0x1.9dbe9c8516cd3p+0,0x1p+0};
double o=77;
TEST("R168_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0edf4e428b66ap+2)));
}
{
double a[]={-0x1.faadf6e02d7dbp-1021,0x1.04b276fbb78f8p+1023,-0x1.d8758da392d04p-1022,-0x1.0fbf081b3a0c3p-1021};
double b[]={0x1.2921d072e6e18p-1,0x1.6fc434343ddb5p-1,0x1.7239e6afffcc1p-1,0x1.0ec734f3e3a16p+1023};
double o=77;
TEST("R169_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7683a65f68487p+1022)));
}
{
double a[]={-0x1.faadf6e02d7dbp-1021,0x1.04b276fbb78f8p+1023,-0x1.d8758da392d04p-1022,-0x1.0fbf081b3a0c3p-1021};
double b[]={0x1.2921d072e6e18p-1,0x1.6fc434343ddb5p-1,0x1.7239e6afffcc1p-1,0x1.0ec734f3e3a16p+1023};
double o=77;
TEST("R169_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.77e09b8f6d8dcp+1023)));
}
{
double a[]={-0x1.faadf6e02d7dbp-1021,0x1.04b276fbb78f8p+1023,-0x1.d8758da392d04p-1022,-0x1.0fbf081b3a0c3p-1021};
double o=77;
TEST("R169_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.04b276fbb78f8p+1023)));
}
{
double a[]={-0x1.faadf6e02d7dbp-1021,0x1.04b276fbb78f8p+1023,-0x1.d8758da392d04p-1022,-0x1.0fbf081b3a0c3p-1021};
double o=77;
TEST("R169_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.04b276fbb78f8p+1023)));
}
{
double a[]={0x1.6998ee2538f03p-667};
double b[]={0x1.6998ee2538f03p-667};
double o=77;
TEST("R170_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.6998ee2538f03p-667};
double b[]={0x1.6998ee2538f03p-667};
double o=77;
TEST("R170_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.6998ee2538f03p-667};
double o=77;
TEST("R170_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6998ee2538f03p-667)));
}
{
double a[]={0x1.6998ee2538f03p-667};
double o=77;
TEST("R170_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6998ee2538f03p-667)));
}
{
double a[]={-0x1.97aa717420179p-1022,0x1.2298ba2323d3bp-1,-0x1.8150ff60e0f33p+1022,-0x1.8ac336caedbf7p+1022,0x1.f50d2af40aabbp+0,-0x1.3ee39b1b3882ep+1023,-0x1.e6804ce78f1d0p-1};
double b[]={0x1.7b97b533e08fdp-887,-0x1.6e877cd535945p+0,0x1.e7c97971d0e34p-517,0x0.aa70bd1cec66bp-1022,0x1.54a52f9ee34e9p+1023,0x1.72e08c0fd8679p-740,-0x1.755ccab04d002p-1021};
double o=77;
TEST("R171_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.97aa717420179p-1022,0x1.2298ba2323d3bp-1,-0x1.8150ff60e0f33p+1022,-0x1.8ac336caedbf7p+1022,0x1.f50d2af40aabbp+0,-0x1.3ee39b1b3882ep+1023,-0x1.e6804ce78f1d0p-1};
double b[]={0x1.7b97b533e08fdp-887,-0x1.6e877cd535945p+0,0x1.e7c97971d0e34p-517,0x0.aa70bd1cec66bp-1022,0x1.54a52f9ee34e9p+1023,0x1.72e08c0fd8679p-740,-0x1.755ccab04d002p-1021};
double o=77;
TEST("R171_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.97aa717420179p-1022,0x1.2298ba2323d3bp-1,-0x1.8150ff60e0f33p+1022,-0x1.8ac336caedbf7p+1022,0x1.f50d2af40aabbp+0,-0x1.3ee39b1b3882ep+1023,-0x1.e6804ce78f1d0p-1};
double o=77;
TEST("R171_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a59fbe9573eb6p+1023)));
}
{
double a[]={-0x1.97aa717420179p-1022,0x1.2298ba2323d3bp-1,-0x1.8150ff60e0f33p+1022,-0x1.8ac336caedbf7p+1022,0x1.f50d2af40aabbp+0,-0x1.3ee39b1b3882ep+1023,-0x1.e6804ce78f1d0p-1};
double o=77;
TEST("R171_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.3d0e3458fce84p-1022,0x1.f9e0a6bd6f180p+1023,-0x1.b39ff7be24e50p-1022,0x0.08e579d947fe8p-1022,-0x1.f322dca3ea63bp+0,0x1.b6a21ebb4bc0ap+1023,-0x1.eedfd7be201f1p+0,-0x1.adb91700776a1p-1021};
double b[]={0x1.a006550366af2p+0,0x0.9c9b9915ba485p-1022,0x1.2f9d793ac3289p-1021,-0x1.ee4ab7157a55cp+1023,0x1.ad98b7cbe3f35p-2,0x1.4312cf4f199c0p-1021,-0x0.c53137daee062p-1022,-0x1.2a1c2c1a62736p-946};
double o=77;
TEST("R172_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.43ad478df63c6p+3)));
}
{
double a[]={-0x1.3d0e3458fce84p-1022,0x1.f9e0a6bd6f180p+1023,-0x1.b39ff7be24e50p-1022,0x0.08e579d947fe8p-1022,-0x1.f322dca3ea63bp+0,0x1.b6a21ebb4bc0ap+1023,-0x1.eedfd7be201f1p+0,-0x1.adb91700776a1p-1021};
double b[]={0x1.a006550366af2p+0,0x0.9c9b9915ba485p-1022,0x1.2f9d793ac3289p-1021,-0x1.ee4ab7157a55cp+1023,0x1.ad98b7cbe3f35p-2,0x1.4312cf4f199c0p-1021,-0x0.c53137daee062p-1022,-0x1.2a1c2c1a62736p-946};
double o=77;
TEST("R172_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.3d0e3458fce84p-1022,0x1.f9e0a6bd6f180p+1023,-0x1.b39ff7be24e50p-1022,0x0.08e579d947fe8p-1022,-0x1.f322dca3ea63bp+0,0x1.b6a21ebb4bc0ap+1023,-0x1.eedfd7be201f1p+0,-0x1.adb91700776a1p-1021};
double o=77;
TEST("R172_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.3d0e3458fce84p-1022,0x1.f9e0a6bd6f180p+1023,-0x1.b39ff7be24e50p-1022,0x0.08e579d947fe8p-1022,-0x1.f322dca3ea63bp+0,0x1.b6a21ebb4bc0ap+1023,-0x1.eedfd7be201f1p+0,-0x1.adb91700776a1p-1021};
double o=77;
TEST("R172_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.15fbcf689f12ap+0,0x1.79836e3be917bp-498,-0x1.ded3f73ad031ep-47,0x1.7327600ddbe04p-1022,0x1.26203960a168ap-1021,-0x1.58e267d10da1bp+840,0x1.37068d6774d1cp-1022};
double b[]={-0x1.7214a7bdefffap+1022,0x1.4f0d38e3b9d9cp+1022,0x0.a8dcd916fd194p-1022,0x1.7ad1c6341f3d5p-1,-0x1.a64c79f9392e2p-1022,0x1.7e65eef17ac86p+481,0x1.02b1e5fc79efdp+0};
double o=77;
TEST("R173_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.15fbcf689f12ap+0,0x1.79836e3be917bp-498,-0x1.ded3f73ad031ep-47,0x1.7327600ddbe04p-1022,0x1.26203960a168ap-1021,-0x1.58e267d10da1bp+840,0x1.37068d6774d1cp-1022};
double b[]={-0x1.7214a7bdefffap+1022,0x1.4f0d38e3b9d9cp+1022,0x0.a8dcd916fd194p-1022,0x1.7ad1c6341f3d5p-1,-0x1.a64c79f9392e2p-1022,0x1.7e65eef17ac86p+481,0x1.02b1e5fc79efdp+0};
double o=77;
TEST("R173_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f337fd6706c66p+1022)));
}
{
double a[]={0x1.15fbcf689f12ap+0,0x1.79836e3be917bp-498,-0x1.ded3f73ad031ep-47,0x1.7327600ddbe04p-1022,0x1.26203960a168ap-1021,-0x1.58e267d10da1bp+840,0x1.37068d6774d1cp-1022};
double o=77;
TEST("R173_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.58e267d10da1bp+840)));
}
{
double a[]={0x1.15fbcf689f12ap+0,0x1.79836e3be917bp-498,-0x1.ded3f73ad031ep-47,0x1.7327600ddbe04p-1022,0x1.26203960a168ap-1021,-0x1.58e267d10da1bp+840,0x1.37068d6774d1cp-1022};
double o=77;
TEST("R173_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.58e267d10da1bp+840)));
}
{
double a[]={-0x1.793d00f332fb3p-1022,-0x1.86f49592e46e8p-1021};
double b[]={0x1.6fb3a2c664ed1p+1023,-0x1.100f446c874efp-1};
double o=77;
TEST("R174_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.0eeb94f0a2524p+2)));
}
{
double a[]={-0x1.793d00f332fb3p-1022,-0x1.86f49592e46e8p-1021};
double b[]={0x1.6fb3a2c664ed1p+1023,-0x1.100f446c874efp-1};
double o=77;
TEST("R174_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fb3a2c664ed1p+1023)));
}
{
double a[]={-0x1.793d00f332fb3p-1022,-0x1.86f49592e46e8p-1021};
double o=77;
TEST("R174_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b213d9dde8219p-1021)));
}
{
double a[]={-0x1.793d00f332fb3p-1022,-0x1.86f49592e46e8p-1021};
double o=77;
TEST("R174_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.21c98b063ef61p-1020)));
}
{
double a[]={0x1.d554f4fff2278p+1022,0x1.d554f4fff2278p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R175_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.d554f4fff2278p+1022,0x1.d554f4fff2278p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R175_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4bde246bb8c8dp+1023)));
}
{
double a[]={0x1.d554f4fff2278p+1022,0x1.d554f4fff2278p+1022,0x1p+0};
double o=77;
TEST("R175_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4bde246bb8c8dp+1023)));
}
{
double a[]={0x1.d554f4fff2278p+1022,0x1.d554f4fff2278p+1022,0x1p+0};
double o=77;
TEST("R175_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d554f4fff2278p+1023)));
}
{
double a[]={0x1.e70b809aa4546p+1022,0x1.57cf163d28a09p-1021,0x1.0b49403b21322p+0,0x1.0d139b1f7aea3p-1,-0x1.9f42241e3a5dep-1021,-0x1.8017caf966683p+0,0x1.ecbd20069794bp+650,-0x1.c2ac19f9659e8p-1};
double b[]={-0x1.6fab4fd18755fp-1,0x1.305a743a92a33p+1022,-0x1.152f2e6275760p+1022,-0x0.50346f691cfa0p-1022,0x1.a887eb6bca0a0p+478,0x1.514358fde6769p+1023,-0x0.750ede4400d30p-1022,-0x1.79417d8122ed4p-673};
double o=77;
TEST("R176_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e70b809aa4546p+1022,0x1.57cf163d28a09p-1021,0x1.0b49403b21322p+0,0x1.0d139b1f7aea3p-1,-0x1.9f42241e3a5dep-1021,-0x1.8017caf966683p+0,0x1.ecbd20069794bp+650,-0x1.c2ac19f9659e8p-1};
double b[]={-0x1.6fab4fd18755fp-1,0x1.305a743a92a33p+1022,-0x1.152f2e6275760p+1022,-0x0.50346f691cfa0p-1022,0x1.a887eb6bca0a0p+478,0x1.514358fde6769p+1023,-0x0.750ede4400d30p-1022,-0x1.79417d8122ed4p-673};
double o=77;
TEST("R176_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d020d98625969p+1023)));
}
{
double a[]={0x1.e70b809aa4546p+1022,0x1.57cf163d28a09p-1021,0x1.0b49403b21322p+0,0x1.0d139b1f7aea3p-1,-0x1.9f42241e3a5dep-1021,-0x1.8017caf966683p+0,0x1.ecbd20069794bp+650,-0x1.c2ac19f9659e8p-1};
double o=77;
TEST("R176_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e70b809aa4546p+1022)));
}
{
double a[]={0x1.e70b809aa4546p+1022,0x1.57cf163d28a09p-1021,0x1.0b49403b21322p+0,0x1.0d139b1f7aea3p-1,-0x1.9f42241e3a5dep-1021,-0x1.8017caf966683p+0,0x1.ecbd20069794bp+650,-0x1.c2ac19f9659e8p-1};
double o=77;
TEST("R176_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e70b809aa4546p+1022)));
}
{
double a[]={0x1.9e4ebcd7a85f5p+1022,-0x1.44adfb7b44296p-1,-0x1.2f7897ed68b84p+1022,-0x1.5205922443633p-1,-0x1.6ef5ed323b2bbp+0,0x1.2edf67517f4e4p+1023,-0x1.6e1cca19252e3p-1021,0x1.0b46a8ccc917ep+1022};
double b[]={-0x1.165b38ebaab03p-1021,0x1.368b45768567fp-1022,-0x1.7e4f478e60510p+0,-0x1.8e60d54f31b75p-1022,-0x1.af88518150cb7p+1023,0x1.c6bc774e67fa6p+0,0x1.12f498b0e6d13p+0,0x1.d30e1487884b5p+1022};
double o=77;
TEST("R177_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.9e4ebcd7a85f5p+1022,-0x1.44adfb7b44296p-1,-0x1.2f7897ed68b84p+1022,-0x1.5205922443633p-1,-0x1.6ef5ed323b2bbp+0,0x1.2edf67517f4e4p+1023,-0x1.6e1cca19252e3p-1021,0x1.0b46a8ccc917ep+1022};
double b[]={-0x1.165b38ebaab03p-1021,0x1.368b45768567fp-1022,-0x1.7e4f478e60510p+0,-0x1.8e60d54f31b75p-1022,-0x1.af88518150cb7p+1023,0x1.c6bc774e67fa6p+0,0x1.12f498b0e6d13p+0,0x1.d30e1487884b5p+1022};
double o=77;
TEST("R177_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.9e4ebcd7a85f5p+1022,-0x1.44adfb7b44296p-1,-0x1.2f7897ed68b84p+1022,-0x1.5205922443633p-1,-0x1.6ef5ed323b2bbp+0,0x1.2edf67517f4e4p+1023,-0x1.6e1cca19252e3p-1021,0x1.0b46a8ccc917ep+1022};
double o=77;
TEST("R177_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2f5b702f04efp+1023)));
}
{
double a[]={0x1.9e4ebcd7a85f5p+1022,-0x1.44adfb7b44296p-1,-0x1.2f7897ed68b84p+1022,-0x1.5205922443633p-1,-0x1.6ef5ed323b2bbp+0,0x1.2edf67517f4e4p+1023,-0x1.6e1cca19252e3p-1021,0x1.0b46a8ccc917ep+1022};
double o=77;
TEST("R177_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a0f5b2948ca78p+1023,0x1.1d296f2c020bfp+1022,-0x1.abcc15dd5d985p+0,-0x1.5b4d93df69466p+0,-0x1.5413f1c358965p-1021,0x1.4a7b694077a51p+1022,-0x1.0aa39cdb4bba7p+1022,-0x1.e6e800f2c24d5p+0};
double b[]={0x1.c76572bd461b4p-1022,-0x1.c02fcd3aa6a55p+1022,-0x1.76e11ed43731ap-1,0x1.407f72dc04914p-1021,0x1.7d2d70302849fp-1022,-0x1.a53d1655f73bcp+1022,0x1.df302d5f24185p+1022,-0x1.f8f2b78f2eaabp+0};
double o=77;
TEST("R178_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a0f5b2948ca78p+1023,0x1.1d296f2c020bfp+1022,-0x1.abcc15dd5d985p+0,-0x1.5b4d93df69466p+0,-0x1.5413f1c358965p-1021,0x1.4a7b694077a51p+1022,-0x1.0aa39cdb4bba7p+1022,-0x1.e6e800f2c24d5p+0};
double b[]={0x1.c76572bd461b4p-1022,-0x1.c02fcd3aa6a55p+1022,-0x1.76e11ed43731ap-1,0x1.407f72dc04914p-1021,0x1.7d2d70302849fp-1022,-0x1.a53d1655f73bcp+1022,0x1.df302d5f24185p+1022,-0x1.f8f2b78f2eaabp+0};
double o=77;
TEST("R178_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a0f5b2948ca78p+1023,0x1.1d296f2c020bfp+1022,-0x1.abcc15dd5d985p+0,-0x1.5b4d93df69466p+0,-0x1.5413f1c358965p-1021,0x1.4a7b694077a51p+1022,-0x1.0aa39cdb4bba7p+1022,-0x1.e6e800f2c24d5p+0};
double o=77;
TEST("R178_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e925491337be5p+1023)));
}
{
double a[]={-0x1.a0f5b2948ca78p+1023,0x1.1d296f2c020bfp+1022,-0x1.abcc15dd5d985p+0,-0x1.5b4d93df69466p+0,-0x1.5413f1c358965p-1021,0x1.4a7b694077a51p+1022,-0x1.0aa39cdb4bba7p+1022,-0x1.e6e800f2c24d5p+0};
double o=77;
TEST("R178_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.9b20fe7bdc4f9p+0,0x0.5f1221af32862p-1022,-0x1.719d857996597p+1022,0x0.bcc8f9aa40989p-1022};
double b[]={0x1.9091414bd12a7p-1022,-0x1.2a3334184a416p-1022,0x1.a205f0a8674ffp-1021,0x1.422401cc0f5a6p+1022};
double o=77;
TEST("R179_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.e4c41babb1b75p+1)));
}
{
double a[]={0x1.9b20fe7bdc4f9p+0,0x0.5f1221af32862p-1022,-0x1.719d857996597p+1022,0x0.bcc8f9aa40989p-1022};
double b[]={0x1.9091414bd12a7p-1022,-0x1.2a3334184a416p-1022,0x1.a205f0a8674ffp-1021,0x1.422401cc0f5a6p+1022};
double o=77;
TEST("R179_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ea4bc103501f5p+1022)));
}
{
double a[]={0x1.9b20fe7bdc4f9p+0,0x0.5f1221af32862p-1022,-0x1.719d857996597p+1022,0x0.bcc8f9aa40989p-1022};
double o=77;
TEST("R179_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.719d857996597p+1022)));
}
{
double a[]={0x1.9b20fe7bdc4f9p+0,0x0.5f1221af32862p-1022,-0x1.719d857996597p+1022,0x0.bcc8f9aa40989p-1022};
double o=77;
TEST("R179_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.719d857996597p+1022)));
}
{
double a[]={0x1.a8e2f94c52c8bp-1021};
double b[]={0x1.a8e2f94c52c8bp-1021};
double o=77;
TEST("R180_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.a8e2f94c52c8bp-1021};
double b[]={0x1.a8e2f94c52c8bp-1021};
double o=77;
TEST("R180_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.a8e2f94c52c8bp-1021};
double o=77;
TEST("R180_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a8e2f94c52c8bp-1021)));
}
{
double a[]={0x1.a8e2f94c52c8bp-1021};
double o=77;
TEST("R180_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a8e2f94c52c8bp-1021)));
}
{
double a[]={0x1.457e0971e89b5p+1022,0x1.590f95f88a80ep+1023,-0x1.34091cb39cd92p-1,-0x1.18fcc39c9d064p-1022};
double b[]={0x1.2ed74d7af5a10p+1022,0x1.d2a7c0906e6b7p+0,-0x1.350c950c48c96p+0,-0x1.aac73aeab4048p-1};
double o=77;
TEST("R181_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.457e0971e89b5p+1022,0x1.590f95f88a80ep+1023,-0x1.34091cb39cd92p-1,-0x1.18fcc39c9d064p-1022};
double b[]={0x1.2ed74d7af5a10p+1022,0x1.d2a7c0906e6b7p+0,-0x1.350c950c48c96p+0,-0x1.aac73aeab4048p-1};
double o=77;
TEST("R181_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.593f27a102913p+1023)));
}
{
double a[]={0x1.457e0971e89b5p+1022,0x1.590f95f88a80ep+1023,-0x1.34091cb39cd92p-1,-0x1.18fcc39c9d064p-1022};
double o=77;
TEST("R181_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7d83b766b6715p+1023)));
}
{
double a[]={0x1.457e0971e89b5p+1022,0x1.590f95f88a80ep+1023,-0x1.34091cb39cd92p-1,-0x1.18fcc39c9d064p-1022};
double o=77;
TEST("R181_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fbce9ab17ece9p+1023)));
}
{
double a[]={-0x1.c5efda23b642bp-1,-0x1.c5efda23b642bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R182_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.c5efda23b642bp-1,-0x1.c5efda23b642bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R182_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e3d719144b109p+0)));
}
{
double a[]={-0x1.c5efda23b642bp-1,-0x1.c5efda23b642bp-1,0x1p+0};
double o=77;
TEST("R182_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9a912f267b7a9p+0)));
}
{
double a[]={-0x1.c5efda23b642bp-1,-0x1.c5efda23b642bp-1,0x1p+0};
double o=77;
TEST("R182_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.62f7ed11db216p+1)));
}
{
double a[]={0x1.b09eb4e1ecf4dp+1022,-0x1.c69bd95c6f1ebp+1022,0x1.fc98e7dad96a2p+401,0x0.2c2fef5abf2fbp-1022,0x1.c49774aa45cf4p-1};
double b[]={-0x1.4ab67fb6fc5c9p-1,0x1.eb62031818be1p+1022,0x1.043ad7137fb81p-1022,-0x1.27849a3c15c1bp+0,0x1.8f8473ea0ec33p+974};
double o=77;
TEST("R183_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.b09eb4e1ecf4dp+1022,-0x1.c69bd95c6f1ebp+1022,0x1.fc98e7dad96a2p+401,0x0.2c2fef5abf2fbp-1022,0x1.c49774aa45cf4p-1};
double b[]={-0x1.4ab67fb6fc5c9p-1,0x1.eb62031818be1p+1022,0x1.043ad7137fb81p-1022,-0x1.27849a3c15c1bp+0,0x1.8f8473ea0ec33p+974};
double o=77;
TEST("R183_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.b09eb4e1ecf4dp+1022,-0x1.c69bd95c6f1ebp+1022,0x1.fc98e7dad96a2p+401,0x0.2c2fef5abf2fbp-1022,0x1.c49774aa45cf4p-1};
double o=77;
TEST("R183_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.39c76fc43793dp+1023)));
}
{
double a[]={0x1.b09eb4e1ecf4dp+1022,-0x1.c69bd95c6f1ebp+1022,0x1.fc98e7dad96a2p+401,0x0.2c2fef5abf2fbp-1022,0x1.c49774aa45cf4p-1};
double o=77;
TEST("R183_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bb9d471f2e09cp+1023)));
}
{
double a[]={-0x1.6d1ebfc49d567p+1022,-0x1.aa7f12590b3c2p-1,-0x1.c62299fd68aecp+0,-0x1.96295ee767cd9p-911,0x1.d4eb9d0afe1a1p-1011,-0x1.e8d3c17333294p+1022,-0x1.88dbb43b48adcp+1023,0x0.e026d3b1a39ebp-1022};
double b[]={-0x1.118eafe223078p-1022,0x1.6d2f3c68195f5p+1023,0x0.2f2653ebe6203p-1022,0x1.e7d0172cc2fadp-1,0x0.7228d76b62e9dp-1022,-0x1.d57c5147b38b3p+0,-0x0.59a1a8573963cp-1022,0x1.7ba24552c90e1p-1021};
double o=77;
TEST("R184_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2013740d20be0p+1022)));
}
{
double a[]={-0x1.6d1ebfc49d567p+1022,-0x1.aa7f12590b3c2p-1,-0x1.c62299fd68aecp+0,-0x1.96295ee767cd9p-911,0x1.d4eb9d0afe1a1p-1011,-0x1.e8d3c17333294p+1022,-0x1.88dbb43b48adcp+1023,0x0.e026d3b1a39ebp-1022};
double b[]={-0x1.118eafe223078p-1022,0x1.6d2f3c68195f5p+1023,0x0.2f2653ebe6203p-1022,0x1.e7d0172cc2fadp-1,0x0.7228d76b62e9dp-1022,-0x1.d57c5147b38b3p+0,-0x0.59a1a8573963cp-1022,0x1.7ba24552c90e1p-1021};
double o=77;
TEST("R184_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.6d1ebfc49d567p+1022,-0x1.aa7f12590b3c2p-1,-0x1.c62299fd68aecp+0,-0x1.96295ee767cd9p-911,0x1.d4eb9d0afe1a1p-1011,-0x1.e8d3c17333294p+1022,-0x1.88dbb43b48adcp+1023,0x0.e026d3b1a39ebp-1022};
double o=77;
TEST("R184_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f165a071acf2dp+1023)));
}
{
double a[]={-0x1.6d1ebfc49d567p+1022,-0x1.aa7f12590b3c2p-1,-0x1.c62299fd68aecp+0,-0x1.96295ee767cd9p-911,0x1.d4eb9d0afe1a1p-1011,-0x1.e8d3c17333294p+1022,-0x1.88dbb43b48adcp+1023,0x0.e026d3b1a39ebp-1022};
double o=77;
TEST("R184_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double b[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double o=77;
TEST("R185_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double b[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double o=77;
TEST("R185_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double o=77;
TEST("R185_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1242f336d60e2p+1023)));
}
{
double a[]={-0x1.f1ed95dccaa53p-1022,-0x1.0387b3ac202acp-1021,0x1.1242f336d60e2p+1023,-0x1.25f9b9db80944p-1021,-0x1.cddc36c6f4651p-652,0x1.1167eea60e2a7p-1022,-0x1.d43c4bcf22f2cp+0,-0x1.f44abb8399965p-1021};
double o=77;
TEST("R185_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1242f336d60e2p+1023)));
}
{
double a[]={0x1.fa56ad19e1aa2p-1,-0x1.d05ce5da39655p+1023,0x0.92f446a520714p-1022,0x1.0cf99bca5db49p-1022,-0x1.4265ff58d35efp+1022};
double b[]={-0x1.8dab59d6e4a84p+1023,-0x1.c3ef857621572p-1022,0x1.ab2ef9da29a28p+1022,-0x1.e54580cea0b03p-1,0x0.b686747f5e82cp-1022};
double o=77;
TEST("R186_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.8945aa03f711ap+1023)));
}
{
double a[]={0x1.fa56ad19e1aa2p-1,-0x1.d05ce5da39655p+1023,0x0.92f446a520714p-1022,0x1.0cf99bca5db49p-1022,-0x1.4265ff58d35efp+1022};
double b[]={-0x1.8dab59d6e4a84p+1023,-0x1.c3ef857621572p-1022,0x1.ab2ef9da29a28p+1022,-0x1.e54580cea0b03p-1,0x0.b686747f5e82cp-1022};
double o=77;
TEST("R186_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.fa56ad19e1aa2p-1,-0x1.d05ce5da39655p+1023,0x0.92f446a520714p-1022,0x1.0cf99bca5db49p-1022,-0x1.4265ff58d35efp+1022};
double o=77;
TEST("R186_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eb8beed7bdbb2p+1023)));
}
{
double a[]={0x1.fa56ad19e1aa2p-1,-0x1.d05ce5da39655p+1023,0x0.92f446a520714p-1022,0x1.0cf99bca5db49p-1022,-0x1.4265ff58d35efp+1022};
double o=77;
TEST("R186_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.c3407f01b6ff3p-1022,0x0.30487febacdd5p-1022,-0x1.b14e1cb42fba7p-932,-0x1.cc9d7d0af8b7dp-1,0x1.b0df726cbea45p-1021,0x1.c30b7bc0cf8d0p+0,0x1.9bf47293b3dccp-1021,-0x1.42fa4005d58e8p-1022};
double b[]={0x1.0b815edcf9221p-1021,0x1.f05b731d42956p+0,0x1.1292849eb65ccp+0,-0x1.f9b36814090b0p+1022,0x1.f360c5dd8f84bp-1,0x1.364fa8901c5adp-1,-0x1.a0331780aa0efp-1022,0x1.8daa5328b616ep-1021};
double o=77;
TEST("R187_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c6f2bc868d570p+1022)));
}
{
double a[]={-0x0.c3407f01b6ff3p-1022,0x0.30487febacdd5p-1022,-0x1.b14e1cb42fba7p-932,-0x1.cc9d7d0af8b7dp-1,0x1.b0df726cbea45p-1021,0x1.c30b7bc0cf8d0p+0,0x1.9bf47293b3dccp-1021,-0x1.42fa4005d58e8p-1022};
double b[]={0x1.0b815edcf9221p-1021,0x1.f05b731d42956p+0,0x1.1292849eb65ccp+0,-0x1.f9b36814090b0p+1022,0x1.f360c5dd8f84bp-1,0x1.364fa8901c5adp-1,-0x1.a0331780aa0efp-1022,0x1.8daa5328b616ep-1021};
double o=77;
TEST("R187_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f9b36814090b0p+1022)));
}
{
double a[]={-0x0.c3407f01b6ff3p-1022,0x0.30487febacdd5p-1022,-0x1.b14e1cb42fba7p-932,-0x1.cc9d7d0af8b7dp-1,0x1.b0df726cbea45p-1021,0x1.c30b7bc0cf8d0p+0,0x1.9bf47293b3dccp-1021,-0x1.42fa4005d58e8p-1022};
double o=77;
TEST("R187_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fa7109eabee6bp+0)));
}
{
double a[]={-0x0.c3407f01b6ff3p-1022,0x0.30487febacdd5p-1022,-0x1.b14e1cb42fba7p-932,-0x1.cc9d7d0af8b7dp-1,0x1.b0df726cbea45p-1021,0x1.c30b7bc0cf8d0p+0,0x1.9bf47293b3dccp-1021,-0x1.42fa4005d58e8p-1022};
double o=77;
TEST("R187_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.54ad1d2325f47p+1)));
}
{
double a[]={0x1.70248a41ae037p-1021};
double b[]={0x1.fca0173949249p+1023};
double o=77;
TEST("R188_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6db75d4b340cap+3)));
}
{
double a[]={0x1.70248a41ae037p-1021};
double b[]={0x1.fca0173949249p+1023};
double o=77;
TEST("R188_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fca0173949249p+1023)));
}
{
double a[]={0x1.70248a41ae037p-1021};
double o=77;
TEST("R188_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.70248a41ae037p-1021)));
}
{
double a[]={0x1.70248a41ae037p-1021};
double o=77;
TEST("R188_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.70248a41ae037p-1021)));
}
{
double a[]={-0x1.b6f477c0b32a0p+1022,-0x1.b6f477c0b32a0p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R189_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.b6f477c0b32a0p+1022,-0x1.b6f477c0b32a0p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R189_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.366355804a806p+1023)));
}
{
double a[]={-0x1.b6f477c0b32a0p+1022,-0x1.b6f477c0b32a0p+1022,0x1p+0};
double o=77;
TEST("R189_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.366355804a806p+1023)));
}
{
double a[]={-0x1.b6f477c0b32a0p+1022,-0x1.b6f477c0b32a0p+1022,0x1p+0};
double o=77;
TEST("R189_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b6f477c0b32a0p+1023)));
}
{
double a[]={-0x1.bfe936b612946p+0};
double b[]={-0x1.bfe936b612946p+0};
double o=77;
TEST("R190_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.87d820c23c00ap+1)));
}
{
double a[]={-0x1.bfe936b612946p+0};
double b[]={-0x1.bfe936b612946p+0};
double o=77;
TEST("R190_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.bfe936b612946p+0};
double o=77;
TEST("R190_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bfe936b612946p+0)));
}
{
double a[]={-0x1.bfe936b612946p+0};
double o=77;
TEST("R190_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bfe936b612946p+0)));
}
{
double a[]={-0x1.16387269484a4p+0,0x1.95ec1fe9c3bf9p+0,0x1.50d92ea1bfb1ap-1};
double b[]={-0x1.4ee2f6f3d0633p+1023,-0x1.8e311e900ff62p+0,0x1.d510b282aaf82p-1};
double o=77;
TEST("R191_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6bf44f7d95422p+1023)));
}
{
double a[]={-0x1.16387269484a4p+0,0x1.95ec1fe9c3bf9p+0,0x1.50d92ea1bfb1ap-1};
double b[]={-0x1.4ee2f6f3d0633p+1023,-0x1.8e311e900ff62p+0,0x1.d510b282aaf82p-1};
double o=77;
TEST("R191_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4ee2f6f3d0633p+1023)));
}
{
double a[]={-0x1.16387269484a4p+0,0x1.95ec1fe9c3bf9p+0,0x1.50d92ea1bfb1ap-1};
double o=77;
TEST("R191_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.041201640990ap+1)));
}
{
double a[]={-0x1.16387269484a4p+0,0x1.95ec1fe9c3bf9p+0,0x1.50d92ea1bfb1ap-1};
double o=77;
TEST("R191_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.aa4894d1f5f15p+1)));
}
{
double a[]={-0x1.e54aa0598a558p+706,-0x1.1832b7311f9eap+1023,0x1.e9536f5f80657p+0,0x1.7f284dedd8936p+1023,-0x1.97fe8497679bcp-891,0x1.c1637583db647p-1022};
double b[]={-0x1.22d00fe60cbd3p-1,-0x1.7a98b6e824485p-1022,-0x1.76e21da99feaep+0,-0x1.b60d87cd6e554p+1023,0x1.20df2f64d7897p+1023,-0x1.12cc3a2e7a469p+770};
double o=77;
TEST("R192_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e54aa0598a558p+706,-0x1.1832b7311f9eap+1023,0x1.e9536f5f80657p+0,0x1.7f284dedd8936p+1023,-0x1.97fe8497679bcp-891,0x1.c1637583db647p-1022};
double b[]={-0x1.22d00fe60cbd3p-1,-0x1.7a98b6e824485p-1022,-0x1.76e21da99feaep+0,-0x1.b60d87cd6e554p+1023,0x1.20df2f64d7897p+1023,-0x1.12cc3a2e7a469p+770};
double o=77;
TEST("R192_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e54aa0598a558p+706,-0x1.1832b7311f9eap+1023,0x1.e9536f5f80657p+0,0x1.7f284dedd8936p+1023,-0x1.97fe8497679bcp-891,0x1.c1637583db647p-1022};
double o=77;
TEST("R192_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.daadf1fcf2beap+1023)));
}
{
double a[]={-0x1.e54aa0598a558p+706,-0x1.1832b7311f9eap+1023,0x1.e9536f5f80657p+0,0x1.7f284dedd8936p+1023,-0x1.97fe8497679bcp-891,0x1.c1637583db647p-1022};
double o=77;
TEST("R192_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.d71e3ed4ce974p-1022,0x1.473bb3d6d60ccp+1022,0x1.916f29cad8be5p-1,-0x1.4d8feb5a9db78p-1022,0x0.ae14deb250f2cp-1022,0x1.472853116c1bep+0,-0x1.cdd51ad595e08p+1023};
double b[]={-0x1.23f676c53d3b9p-1021,-0x1.6ce0950f96977p-49,-0x1.707c5bd5ccaa2p-1022,-0x1.e71547642a944p+530,0x1.f63b2cb064bddp-489,0x1.105501f9ef733p+0,-0x1.7da9b70d0b456p-1022};
double o=77;
TEST("R193_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.d267f67c80ff9p+973)));
}
{
double a[]={-0x0.d71e3ed4ce974p-1022,0x1.473bb3d6d60ccp+1022,0x1.916f29cad8be5p-1,-0x1.4d8feb5a9db78p-1022,0x0.ae14deb250f2cp-1022,0x1.472853116c1bep+0,-0x1.cdd51ad595e08p+1023};
double b[]={-0x1.23f676c53d3b9p-1021,-0x1.6ce0950f96977p-49,-0x1.707c5bd5ccaa2p-1022,-0x1.e71547642a944p+530,0x1.f63b2cb064bddp-489,0x1.105501f9ef733p+0,-0x1.7da9b70d0b456p-1022};
double o=77;
TEST("R193_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e9f57202b1a3ep+1023)));
}
{
double a[]={-0x0.d71e3ed4ce974p-1022,0x1.473bb3d6d60ccp+1022,0x1.916f29cad8be5p-1,-0x1.4d8feb5a9db78p-1022,0x0.ae14deb250f2cp-1022,0x1.472853116c1bep+0,-0x1.cdd51ad595e08p+1023};
double o=77;
TEST("R193_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e9f57202b1a3ep+1023)));
}
{
double a[]={-0x0.d71e3ed4ce974p-1022,0x1.473bb3d6d60ccp+1022,0x1.916f29cad8be5p-1,-0x1.4d8feb5a9db78p-1022,0x0.ae14deb250f2cp-1022,0x1.472853116c1bep+0,-0x1.cdd51ad595e08p+1023};
double o=77;
TEST("R193_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.7c73ee9790d07p+1022};
double b[]={0x1.edbcc79cebdecp-1};
double o=77;
TEST("R194_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6ee1e822366b3p+1022)));
}
{
double a[]={0x1.7c73ee9790d07p+1022};
double b[]={0x1.edbcc79cebdecp-1};
double o=77;
TEST("R194_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c73ee9790d07p+1022)));
}
{
double a[]={0x1.7c73ee9790d07p+1022};
double o=77;
TEST("R194_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c73ee9790d07p+1022)));
}
{
double a[]={0x1.7c73ee9790d07p+1022};
double o=77;
TEST("R194_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c73ee9790d07p+1022)));
}
{
double a[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double b[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double o=77;
TEST("R195_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double b[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double o=77;
TEST("R195_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double o=77;
TEST("R195_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f69005c84ec08p+1023)));
}
{
double a[]={0x1.76a160d900455p-1,0x1.5f34b5f8e30e3p+1022,-0x1.d6e2949d94d95p+1023,-0x1.00d8ac2ababf7p-1021,-0x1.d4f3928e6a49ap-680};
double o=77;
TEST("R195_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.db00c7e281395p+1022,0x1.db00c7e281395p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R196_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.db00c7e281395p+1022,0x1.db00c7e281395p+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R196_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4fe0bc98736bcp+1023)));
}
{
double a[]={0x1.db00c7e281395p+1022,0x1.db00c7e281395p+1022,0x1p+0};
double o=77;
TEST("R196_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4fe0bc98736bcp+1023)));
}
{
double a[]={0x1.db00c7e281395p+1022,0x1.db00c7e281395p+1022,0x1p+0};
double o=77;
TEST("R196_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.db00c7e281395p+1023)));
}
{
double a[]={-0x1.bbf39d5d171f1p+1022,0x1.291c505b8a8d8p-1};
double b[]={-0x1.93661defc0a71p+1022,0x1.a2e90095eb61ap-224};
double o=77;
TEST("R197_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.bbf39d5d171f1p+1022,0x1.291c505b8a8d8p-1};
double b[]={-0x1.93661defc0a71p+1022,0x1.a2e90095eb61ap-224};
double o=77;
TEST("R197_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.446bfb6ab3c00p+1019)));
}
{
double a[]={-0x1.bbf39d5d171f1p+1022,0x1.291c505b8a8d8p-1};
double o=77;
TEST("R197_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bbf39d5d171f1p+1022)));
}
{
double a[]={-0x1.bbf39d5d171f1p+1022,0x1.291c505b8a8d8p-1};
double o=77;
TEST("R197_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bbf39d5d171f1p+1022)));
}
{
double a[]={-0x1.3588f873663e9p+116,0x1.57cd1f868020ap+0,0x1.c953015ba5f68p+1022};
double b[]={0x1.c9d9ad4aaf6dap+1023,0x1.91cb0d82d1139p-1022,0x1.cddf0b03a11f0p+0};
double o=77;
TEST("R198_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.3588f873663e9p+116,0x1.57cd1f868020ap+0,0x1.c953015ba5f68p+1022};
double b[]={0x1.c9d9ad4aaf6dap+1023,0x1.91cb0d82d1139p-1022,0x1.cddf0b03a11f0p+0};
double o=77;
TEST("R198_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ffc64d8eede0fp+1023)));
}
{
double a[]={-0x1.3588f873663e9p+116,0x1.57cd1f868020ap+0,0x1.c953015ba5f68p+1022};
double o=77;
TEST("R198_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c953015ba5f68p+1022)));
}
{
double a[]={-0x1.3588f873663e9p+116,0x1.57cd1f868020ap+0,0x1.c953015ba5f68p+1022};
double o=77;
TEST("R198_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c953015ba5f68p+1022)));
}
{
double a[]={0x1.6af6e6d7c8fb1p+1022,-0x0.7bf02199e07fdp-1022,-0x1.18f3f4b087c3fp+1023,0x1.94ed1cc1d5870p-1022,0x1.7f245b09be5ddp+656,0x0.19f6c2c5064d3p-1022,-0x1.fe4fe911e4f5ap-1,-0x1.835a42d810731p+0};
double b[]={-0x1.4e080b1dc29bdp+1023,-0x1.b9cdab8f704d3p+0,0x1.6f90f7804ba7cp-1022,-0x1.42433460782d3p-1021,-0x1.494b99c02749ep-1021,0x1.51759ee4da7b5p-1,-0x1.137cb3d5c951ep-1021,0x1.89ae8064c86b4p-3};
double o=77;
TEST("R199_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.6af6e6d7c8fb1p+1022,-0x0.7bf02199e07fdp-1022,-0x1.18f3f4b087c3fp+1023,0x1.94ed1cc1d5870p-1022,0x1.7f245b09be5ddp+656,0x0.19f6c2c5064d3p-1022,-0x1.fe4fe911e4f5ap-1,-0x1.835a42d810731p+0};
double b[]={-0x1.4e080b1dc29bdp+1023,-0x1.b9cdab8f704d3p+0,0x1.6f90f7804ba7cp-1022,-0x1.42433460782d3p-1021,-0x1.494b99c02749ep-1021,0x1.51759ee4da7b5p-1,-0x1.137cb3d5c951ep-1021,0x1.89ae8064c86b4p-3};
double o=77;
TEST("R199_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.6af6e6d7c8fb1p+1022,-0x0.7bf02199e07fdp-1022,-0x1.18f3f4b087c3fp+1023,0x1.94ed1cc1d5870p-1022,0x1.7f245b09be5ddp+656,0x0.19f6c2c5064d3p-1022,-0x1.fe4fe911e4f5ap-1,-0x1.835a42d810731p+0};
double o=77;
TEST("R199_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4e786396e7b3dp+1023)));
}
{
double a[]={0x1.6af6e6d7c8fb1p+1022,-0x0.7bf02199e07fdp-1022,-0x1.18f3f4b087c3fp+1023,0x1.94ed1cc1d5870p-1022,0x1.7f245b09be5ddp+656,0x0.19f6c2c5064d3p-1022,-0x1.fe4fe911e4f5ap-1,-0x1.835a42d810731p+0};
double o=77;
TEST("R199_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ce6f681c6c418p+1023)));
}
{
double a[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double b[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double o=77;
TEST("R200_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.518067a5e85bfp+2)));
}
{
double a[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double b[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double o=77;
TEST("R200_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double o=77;
TEST("R200_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.25f0804f1af75p+1)));
}
{
double a[]={-0x1.85af084ac10b9p+0,0x0.2b7fc3201f7f8p-1022,0x1.b82b1c0f9d14ep+0,0x1.883855c8577c8p-1021,0x1.2fe0f9d21fc57p-396};
double o=77;
TEST("R200_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9eed122d2f104p+1)));
}
{
double a[]={0x1.d75ec6e614a38p+0};
double b[]={-0x1.861a525b8f66ep-1021};
double o=77;
TEST("R201_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.67256d23d4a08p-1020)));
}
{
double a[]={0x1.d75ec6e614a38p+0};
double b[]={-0x1.861a525b8f66ep-1021};
double o=77;
TEST("R201_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d75ec6e614a38p+0)));
}
{
double a[]={0x1.d75ec6e614a38p+0};
double o=77;
TEST("R201_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d75ec6e614a38p+0)));
}
{
double a[]={0x1.d75ec6e614a38p+0};
double o=77;
TEST("R201_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d75ec6e614a38p+0)));
}
{
double a[]={0x1.c29b47fea9b54p+1022,-0x1.1144678fba148p-660,-0x1.44d376f0ede4bp-1021,-0x0.3332e19adb207p-1022,-0x1.d60582df04d2cp-1021,0x1.c2352cbea70a9p-1};
double b[]={-0x0.7aef3aa69d80cp-1022,0x1.77561a9069091p+0,-0x1.44d8fb6b254f0p-1022,-0x1.c56e138d6bbf6p-1021,-0x1.f4bc39ef4a483p-1021,-0x1.a0034f15bc56bp+0};
double o=77;
TEST("R202_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.231899dc81f29p+1)));
}
{
double a[]={0x1.c29b47fea9b54p+1022,-0x1.1144678fba148p-660,-0x1.44d376f0ede4bp-1021,-0x0.3332e19adb207p-1022,-0x1.d60582df04d2cp-1021,0x1.c2352cbea70a9p-1};
double b[]={-0x0.7aef3aa69d80cp-1022,0x1.77561a9069091p+0,-0x1.44d8fb6b254f0p-1022,-0x1.c56e138d6bbf6p-1021,-0x1.f4bc39ef4a483p-1021,-0x1.a0034f15bc56bp+0};
double o=77;
TEST("R202_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c29b47fea9b54p+1022)));
}
{
double a[]={0x1.c29b47fea9b54p+1022,-0x1.1144678fba148p-660,-0x1.44d376f0ede4bp-1021,-0x0.3332e19adb207p-1022,-0x1.d60582df04d2cp-1021,0x1.c2352cbea70a9p-1};
double o=77;
TEST("R202_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c29b47fea9b54p+1022)));
}
{
double a[]={0x1.c29b47fea9b54p+1022,-0x1.1144678fba148p-660,-0x1.44d376f0ede4bp-1021,-0x0.3332e19adb207p-1022,-0x1.d60582df04d2cp-1021,0x1.c2352cbea70a9p-1};
double o=77;
TEST("R202_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c29b47fea9b54p+1022)));
}
{
double a[]={-0x0.f8a975847814fp-1022,-0x0.f8a975847814fp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R203_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.f8a975847814fp-1022,-0x0.f8a975847814fp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R203_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x0.f8a975847814fp-1022,-0x0.f8a975847814fp-1022,0x1p+0};
double o=77;
TEST("R203_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.f8a975847814fp-1022,-0x0.f8a975847814fp-1022,0x1p+0};
double o=77;
TEST("R203_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.6e6b198ba4bcbp-1022,-0x1.f2961a136ddc8p+1022,-0x1.ff4be3f59b7aep+0};
double b[]={0x1.3af26c2b18b58p+1022,0x1.cf3cccfb5283ap+1023,-0x1.e318725d1a5cdp-1021};
double o=77;
TEST("R204_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.6e6b198ba4bcbp-1022,-0x1.f2961a136ddc8p+1022,-0x1.ff4be3f59b7aep+0};
double b[]={0x1.3af26c2b18b58p+1022,0x1.cf3cccfb5283ap+1023,-0x1.e318725d1a5cdp-1021};
double o=77;
TEST("R204_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.6e6b198ba4bcbp-1022,-0x1.f2961a136ddc8p+1022,-0x1.ff4be3f59b7aep+0};
double o=77;
TEST("R204_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f2961a136ddc8p+1022)));
}
{
double a[]={-0x1.6e6b198ba4bcbp-1022,-0x1.f2961a136ddc8p+1022,-0x1.ff4be3f59b7aep+0};
double o=77;
TEST("R204_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f2961a136ddc8p+1022)));
}
{
double a[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double b[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double o=77;
TEST("R205_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double b[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double o=77;
TEST("R205_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double o=77;
TEST("R205_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e7dae360afabep+1023,0x1.53c6d0df338ccp+1023,-0x1.cfc4bc9263f29p-1022,0x1.3b70b7dbb509ap+0,-0x1.70b87db81f8b8p+0,-0x1.33fb313d5bcd0p+1023,-0x0.b2f22f91073d5p-1022};
double o=77;
TEST("R205_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.cfdc946f9e3b1p+1022,-0x1.c90d174e15141p+1023,0x1.88732af778fcbp+250,-0x1.799bc3bc9a92dp+1022,-0x1.d02be5b03240fp+1022};
double b[]={-0x1.a5180e7db4031p-1022,0x1.03df934a738adp-1,0x1.4a5e6ced42f70p+1023,-0x1.49def29d0b412p-1,0x1.454da387efedap+0};
double o=77;
TEST("R206_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.cfdc946f9e3b1p+1022,-0x1.c90d174e15141p+1023,0x1.88732af778fcbp+250,-0x1.799bc3bc9a92dp+1022,-0x1.d02be5b03240fp+1022};
double b[]={-0x1.a5180e7db4031p-1022,0x1.03df934a738adp-1,0x1.4a5e6ced42f70p+1023,-0x1.49def29d0b412p-1,0x1.454da387efedap+0};
double o=77;
TEST("R206_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.cfdc946f9e3b1p+1022,-0x1.c90d174e15141p+1023,0x1.88732af778fcbp+250,-0x1.799bc3bc9a92dp+1022,-0x1.d02be5b03240fp+1022};
double o=77;
TEST("R206_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.cfdc946f9e3b1p+1022,-0x1.c90d174e15141p+1023,0x1.88732af778fcbp+250,-0x1.799bc3bc9a92dp+1022,-0x1.d02be5b03240fp+1022};
double o=77;
TEST("R206_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.d87abba6102e2p-1022,-0x1.86b132e149287p-1021,-0x1.0798c87c3ae9ap-171,-0x0.41a83c50d2cfcp-1022};
double b[]={0x1.964b54a6023d7p+0,-0x1.b686b15a6d300p-1022,-0x1.b015454d9301ep-1,0x1.b13449fae5930p+1023};
double o=77;
TEST("R207_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.bc6bdca91d6d7p-1)));
}
{
double a[]={-0x0.d87abba6102e2p-1022,-0x1.86b132e149287p-1021,-0x1.0798c87c3ae9ap-171,-0x0.41a83c50d2cfcp-1022};
double b[]={0x1.964b54a6023d7p+0,-0x1.b686b15a6d300p-1022,-0x1.b015454d9301ep-1,0x1.b13449fae5930p+1023};
double o=77;
TEST("R207_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b13449fae5930p+1023)));
}
{
double a[]={-0x0.d87abba6102e2p-1022,-0x1.86b132e149287p-1021,-0x1.0798c87c3ae9ap-171,-0x0.41a83c50d2cfcp-1022};
double o=77;
TEST("R207_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0798c87c3ae9ap-171)));
}
{
double a[]={-0x0.d87abba6102e2p-1022,-0x1.86b132e149287p-1021,-0x1.0798c87c3ae9ap-171,-0x0.41a83c50d2cfcp-1022};
double o=77;
TEST("R207_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0798c87c3ae9ap-171)));
}
{
double a[]={0x1.9f9f0aa4d07dap+113,-0x1.0abbc43714d57p+1022,0x1.91bd90b692d61p+1023};
double b[]={0x1.d33775bb7cccfp+1022,0x1.dcc76ca5727e0p+616,0x1.7213305b80c16p-1};
double o=77;
TEST("R208_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.9f9f0aa4d07dap+113,-0x1.0abbc43714d57p+1022,0x1.91bd90b692d61p+1023};
double b[]={0x1.d33775bb7cccfp+1022,0x1.dcc76ca5727e0p+616,0x1.7213305b80c16p-1};
double o=77;
TEST("R208_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e37b6bb916107p+1023)));
}
{
double a[]={0x1.9f9f0aa4d07dap+113,-0x1.0abbc43714d57p+1022,0x1.91bd90b692d61p+1023};
double o=77;
TEST("R208_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a74c90195932dp+1023)));
}
{
double a[]={0x1.9f9f0aa4d07dap+113,-0x1.0abbc43714d57p+1022,0x1.91bd90b692d61p+1023};
double o=77;
TEST("R208_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.1e3ec6b271384p+1022,0x0.de6c39b329d9fp-1022,-0x0.1041ae94a6abep-1022};
double b[]={-0x1.b576736bfd191p+0,0x1.b26d48368f858p+1023,-0x1.77dee7fec1017p-1022};
double o=77;
TEST("R209_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.e9259b2d24048p+1022)));
}
{
double a[]={0x1.1e3ec6b271384p+1022,0x0.de6c39b329d9fp-1022,-0x0.1041ae94a6abep-1022};
double b[]={-0x1.b576736bfd191p+0,0x1.b26d48368f858p+1023,-0x1.77dee7fec1017p-1022};
double o=77;
TEST("R209_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c9654a9379371p+1023)));
}
{
double a[]={0x1.1e3ec6b271384p+1022,0x0.de6c39b329d9fp-1022,-0x0.1041ae94a6abep-1022};
double o=77;
TEST("R209_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1e3ec6b271384p+1022)));
}
{
double a[]={0x1.1e3ec6b271384p+1022,0x0.de6c39b329d9fp-1022,-0x0.1041ae94a6abep-1022};
double o=77;
TEST("R209_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.1e3ec6b271384p+1022)));
}
{
double a[]={-0x1.0d2b34f40dae3p+0,-0x1.0d2b34f40dae3p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R210_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.0d2b34f40dae3p+0,-0x1.0d2b34f40dae3p+0,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R210_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.06aabbcf1775cp+1)));
}
{
double a[]={-0x1.0d2b34f40dae3p+0,-0x1.0d2b34f40dae3p+0,0x1p+0};
double o=77;
TEST("R210_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cabcaddc1fdc1p+0)));
}
{
double a[]={-0x1.0d2b34f40dae3p+0,-0x1.0d2b34f40dae3p+0,0x1p+0};
double o=77;
TEST("R210_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8d2b34f40dae3p+1)));
}
{
double a[]={-0x1.4dcaae55945cap-184,0x1.84de0b9e2d0eep+1023,0x0.e846b74e6233ap-1022,-0x1.1f62b971c8caap-1,0x1.f1715d8526225p+1023,-0x0.bfa5f1d2029fep-1022,-0x1.f992089f0a943p-1022};
double b[]={-0x0.5bfd3e0c2f117p-1022,-0x1.9dcceb6d53257p+1023,0x1.e79319278686bp+1022,-0x1.45ee87ed1061ap+1023,0x1.0802c9f1140a0p-1021,-0x1.c104f059c11b3p-1021,0x1.58dfd76bfacefp+1022};
double o=77;
TEST("R211_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4dcaae55945cap-184,0x1.84de0b9e2d0eep+1023,0x0.e846b74e6233ap-1022,-0x1.1f62b971c8caap-1,0x1.f1715d8526225p+1023,-0x0.bfa5f1d2029fep-1022,-0x1.f992089f0a943p-1022};
double b[]={-0x0.5bfd3e0c2f117p-1022,-0x1.9dcceb6d53257p+1023,0x1.e79319278686bp+1022,-0x1.45ee87ed1061ap+1023,0x1.0802c9f1140a0p-1021,-0x1.c104f059c11b3p-1021,0x1.58dfd76bfacefp+1022};
double o=77;
TEST("R211_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4dcaae55945cap-184,0x1.84de0b9e2d0eep+1023,0x0.e846b74e6233ap-1022,-0x1.1f62b971c8caap-1,0x1.f1715d8526225p+1023,-0x0.bfa5f1d2029fep-1022,-0x1.f992089f0a943p-1022};
double o=77;
TEST("R211_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4dcaae55945cap-184,0x1.84de0b9e2d0eep+1023,0x0.e846b74e6233ap-1022,-0x1.1f62b971c8caap-1,0x1.f1715d8526225p+1023,-0x0.bfa5f1d2029fep-1022,-0x1.f992089f0a943p-1022};
double o=77;
TEST("R211_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.de93a52fec5f2p-1021,-0x1.e5c3110a40a97p-717,-0x1.832f58485f172p+809,0x1.e6ae71338f23bp+1022,0x1.552ad75b45e99p+104,-0x1.14d28ea1b78dap-1021};
double b[]={0x1.9dd2100a0e2efp-1021,0x1.90637b86f4333p-1,0x1.714ee86303c30p+1023,-0x1.a2e162a697cd9p+1023,0x1.f1156cc8dd17ep-1021,0x1.800de01c395b1p+1023};
double o=77;
TEST("R212_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.de93a52fec5f2p-1021,-0x1.e5c3110a40a97p-717,-0x1.832f58485f172p+809,0x1.e6ae71338f23bp+1022,0x1.552ad75b45e99p+104,-0x1.14d28ea1b78dap-1021};
double b[]={0x1.9dd2100a0e2efp-1021,0x1.90637b86f4333p-1,0x1.714ee86303c30p+1023,-0x1.a2e162a697cd9p+1023,0x1.f1156cc8dd17ep-1021,0x1.800de01c395b1p+1023};
double o=77;
TEST("R212_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.de93a52fec5f2p-1021,-0x1.e5c3110a40a97p-717,-0x1.832f58485f172p+809,0x1.e6ae71338f23bp+1022,0x1.552ad75b45e99p+104,-0x1.14d28ea1b78dap-1021};
double o=77;
TEST("R212_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e6ae71338f23bp+1022)));
}
{
double a[]={0x1.de93a52fec5f2p-1021,-0x1.e5c3110a40a97p-717,-0x1.832f58485f172p+809,0x1.e6ae71338f23bp+1022,0x1.552ad75b45e99p+104,-0x1.14d28ea1b78dap-1021};
double o=77;
TEST("R212_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e6ae71338f23bp+1022)));
}
{
double a[]={-0x1.6f2ae8c2c8022p+1023,0x1.076ef5b117d91p-1022,0x1.058a9acf2265cp-1,-0x1.f16b22ad89402p+0};
double b[]={-0x1.35735f492bbcfp-1,-0x1.f3896445ac8b2p+0,-0x1.1d298c3d2aff9p-1021,0x1.549a6301209c6p+1023};
double o=77;
TEST("R213_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.b7e422ee313e1p+1023)));
}
{
double a[]={-0x1.6f2ae8c2c8022p+1023,0x1.076ef5b117d91p-1022,0x1.058a9acf2265cp-1,-0x1.f16b22ad89402p+0};
double b[]={-0x1.35735f492bbcfp-1,-0x1.f3896445ac8b2p+0,-0x1.1d298c3d2aff9p-1021,0x1.549a6301209c6p+1023};
double o=77;
TEST("R213_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f4d263c62ad22p+1023)));
}
{
double a[]={-0x1.6f2ae8c2c8022p+1023,0x1.076ef5b117d91p-1022,0x1.058a9acf2265cp-1,-0x1.f16b22ad89402p+0};
double o=77;
TEST("R213_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6f2ae8c2c8022p+1023)));
}
{
double a[]={-0x1.6f2ae8c2c8022p+1023,0x1.076ef5b117d91p-1022,0x1.058a9acf2265cp-1,-0x1.f16b22ad89402p+0};
double o=77;
TEST("R213_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6f2ae8c2c8022p+1023)));
}
{
double a[]={-0x1.3584b535f861ep-1021,0x1.62c2566868289p-1022,0x1.cbce96aee2e52p-1,0x1.5d2e43d622230p+1022};
double b[]={-0x1.36c95904664d2p-1021,-0x1.2317326e07143p+1022,0x1.e6726c162b5e8p+1022,-0x1.a3735d4f910fdp-1};
double o=77;
TEST("R214_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2d97a21bccff1p+1021)));
}
{
double a[]={-0x1.3584b535f861ep-1021,0x1.62c2566868289p-1022,0x1.cbce96aee2e52p-1,0x1.5d2e43d622230p+1022};
double b[]={-0x1.36c95904664d2p-1021,-0x1.2317326e07143p+1022,0x1.e6726c162b5e8p+1022,-0x1.a3735d4f910fdp-1};
double o=77;
TEST("R214_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4ce695dcfa47ap+1023)));
}
{
double a[]={-0x1.3584b535f861ep-1021,0x1.62c2566868289p-1022,0x1.cbce96aee2e52p-1,0x1.5d2e43d622230p+1022};
double o=77;
TEST("R214_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5d2e43d622230p+1022)));
}
{
double a[]={-0x1.3584b535f861ep-1021,0x1.62c2566868289p-1022,0x1.cbce96aee2e52p-1,0x1.5d2e43d622230p+1022};
double o=77;
TEST("R214_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5d2e43d622230p+1022)));
}
{
double a[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double b[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double o=77;
TEST("R215_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double b[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double o=77;
TEST("R215_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double o=77;
TEST("R215_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.80beecd2293e1p+1023,0x1.c5dabbdd2ef61p+384,0x1.771f181a8db0cp+1023,-0x1.e525f43d189fcp+1023,0x1.249fe208f9584p+1022,-0x1.392d25d5f7e9ap+891,-0x0.b57422d1d7204p-1022,-0x1.d8503af09745fp-1022};
double o=77;
TEST("R215_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2afa1ed63f24ap-1,0x1.bf58942806f38p-1021,0x1.d34115cdf7686p+1023,0x1.b596410815e3bp+0,0x1.844b8e83a3341p-1021,-0x1.185e4dd212711p-392,-0x0.5c7b400ae8d9cp-1022};
double b[]={-0x1.5efba107cb636p-1022,-0x1.362f42fa86482p-1022,-0x1.943b925144ab1p+1023,-0x1.9a63bf74ce3e0p+1023,0x1.5edb4e6fd61b0p+1023,0x1.e70d8f709f350p-572,0x0.b7752ef1121ffp-1022};
double o=77;
TEST("R216_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2afa1ed63f24ap-1,0x1.bf58942806f38p-1021,0x1.d34115cdf7686p+1023,0x1.b596410815e3bp+0,0x1.844b8e83a3341p-1021,-0x1.185e4dd212711p-392,-0x0.5c7b400ae8d9cp-1022};
double b[]={-0x1.5efba107cb636p-1022,-0x1.362f42fa86482p-1022,-0x1.943b925144ab1p+1023,-0x1.9a63bf74ce3e0p+1023,0x1.5edb4e6fd61b0p+1023,0x1.e70d8f709f350p-572,0x0.b7752ef1121ffp-1022};
double o=77;
TEST("R216_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2afa1ed63f24ap-1,0x1.bf58942806f38p-1021,0x1.d34115cdf7686p+1023,0x1.b596410815e3bp+0,0x1.844b8e83a3341p-1021,-0x1.185e4dd212711p-392,-0x0.5c7b400ae8d9cp-1022};
double o=77;
TEST("R216_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d34115cdf7686p+1023)));
}
{
double a[]={0x1.2afa1ed63f24ap-1,0x1.bf58942806f38p-1021,0x1.d34115cdf7686p+1023,0x1.b596410815e3bp+0,0x1.844b8e83a3341p-1021,-0x1.185e4dd212711p-392,-0x0.5c7b400ae8d9cp-1022};
double o=77;
TEST("R216_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d34115cdf7686p+1023)));
}
{
double a[]={-0x0.5583f8edc9edfp-1022,-0x0.5583f8edc9edfp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R217_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.5583f8edc9edfp-1022,-0x0.5583f8edc9edfp-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R217_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x0.5583f8edc9edfp-1022,-0x0.5583f8edc9edfp-1022,0x1p+0};
double o=77;
TEST("R217_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x0.5583f8edc9edfp-1022,-0x0.5583f8edc9edfp-1022,0x1p+0};
double o=77;
TEST("R217_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.48bb5610eac9ep+463,0x1.29963d5eef4edp+948,-0x1.760846e93b92bp+1023,0x1.f4c50673d83e1p-1022,-0x1.ea4141d7f0433p+1023};
double b[]={-0x0.a1c8b422e4fc5p-1022,0x0.079d1b9609d18p-1022,-0x1.b1d7c1d68232ep-515,-0x1.bc1b37c28ed1cp+1022,0x1.7275249d4b4dcp-560};
double o=77;
TEST("R218_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3cef9e0cd914dp+509)));
}
{
double a[]={0x1.48bb5610eac9ep+463,0x1.29963d5eef4edp+948,-0x1.760846e93b92bp+1023,0x1.f4c50673d83e1p-1022,-0x1.ea4141d7f0433p+1023};
double b[]={-0x0.a1c8b422e4fc5p-1022,0x0.079d1b9609d18p-1022,-0x1.b1d7c1d68232ep-515,-0x1.bc1b37c28ed1cp+1022,0x1.7275249d4b4dcp-560};
double o=77;
TEST("R218_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.48bb5610eac9ep+463,0x1.29963d5eef4edp+948,-0x1.760846e93b92bp+1023,0x1.f4c50673d83e1p-1022,-0x1.ea4141d7f0433p+1023};
double o=77;
TEST("R218_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.48bb5610eac9ep+463,0x1.29963d5eef4edp+948,-0x1.760846e93b92bp+1023,0x1.f4c50673d83e1p-1022,-0x1.ea4141d7f0433p+1023};
double o=77;
TEST("R218_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.c6b718c6e1cd4p-1021,0x1.d0904039510a4p-688,-0x1.c567a83c6efbbp+0};
double b[]={0x1.6586c5743926ep-1022,0x1.8aabe56cf8914p-1,-0x1.deeb22c33db8dp-1};
double o=77;
TEST("R219_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a81bffeceb290p+0)));
}
{
double a[]={-0x1.c6b718c6e1cd4p-1021,0x1.d0904039510a4p-688,-0x1.c567a83c6efbbp+0};
double b[]={0x1.6586c5743926ep-1022,0x1.8aabe56cf8914p-1,-0x1.deeb22c33db8dp-1};
double o=77;
TEST("R219_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.230e932714230p+0)));
}
{
double a[]={-0x1.c6b718c6e1cd4p-1021,0x1.d0904039510a4p-688,-0x1.c567a83c6efbbp+0};
double o=77;
TEST("R219_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c567a83c6efbbp+0)));
}
{
double a[]={-0x1.c6b718c6e1cd4p-1021,0x1.d0904039510a4p-688,-0x1.c567a83c6efbbp+0};
double o=77;
TEST("R219_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c567a83c6efbbp+0)));
}
{
double a[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double b[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double o=77;
TEST("R220_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double b[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double o=77;
TEST("R220_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double o=77;
TEST("R220_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c708af66ffa68p-1021)));
}
{
double a[]={0x1.790b48574e01bp-1021,-0x1.4221f6c89eff0p-1022,0x1.8ab8b7fb36809p-1022};
double o=77;
TEST("R220_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6fbc4fdc9c60cp-1020)));
}
{
double a[]={-0x1.b5a897019c703p-1022,0x1.329acb1002345p+0,0x0.3d59c65555702p-1022};
double b[]={0x0.e0883a3579b89p-1022,0x0.aa95ce1217eaep-1022,-0x1.9e1da7927b308p+1023};
double o=77;
TEST("R221_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.8cf928488bc23p-1)));
}
{
double a[]={-0x1.b5a897019c703p-1022,0x1.329acb1002345p+0,0x0.3d59c65555702p-1022};
double b[]={0x0.e0883a3579b89p-1022,0x0.aa95ce1217eaep-1022,-0x1.9e1da7927b308p+1023};
double o=77;
TEST("R221_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9e1da7927b308p+1023)));
}
{
double a[]={-0x1.b5a897019c703p-1022,0x1.329acb1002345p+0,0x0.3d59c65555702p-1022};
double o=77;
TEST("R221_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.329acb1002345p+0)));
}
{
double a[]={-0x1.b5a897019c703p-1022,0x1.329acb1002345p+0,0x0.3d59c65555702p-1022};
double o=77;
TEST("R221_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.329acb1002345p+0)));
}
{
double a[]={-0x1.752e7630ee8efp+1022,0x1.2830b256373cap-1022,-0x1.2a623c4c2e033p-1,-0x1.31d8f2b4cf7f8p+1022,0x1.7dbee504720ffp-1022,-0x1.a118b633d725fp+1022,0x1.d9c61bcebb0bfp+1023};
double b[]={-0x1.3347743ab07b4p-1,-0x1.5cbc69aeeee08p+510,0x1.b90e66a06fb46p-1022,-0x1.998a4c921ee03p-1022,-0x1.becb76264bbf0p-1022,-0x1.d4b0cc9804a4cp+853,-0x1.288147336d979p-228};
double o=77;
TEST("R222_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.752e7630ee8efp+1022,0x1.2830b256373cap-1022,-0x1.2a623c4c2e033p-1,-0x1.31d8f2b4cf7f8p+1022,0x1.7dbee504720ffp-1022,-0x1.a118b633d725fp+1022,0x1.d9c61bcebb0bfp+1023};
double b[]={-0x1.3347743ab07b4p-1,-0x1.5cbc69aeeee08p+510,0x1.b90e66a06fb46p-1022,-0x1.998a4c921ee03p-1022,-0x1.becb76264bbf0p-1022,-0x1.d4b0cc9804a4cp+853,-0x1.288147336d979p-228};
double o=77;
TEST("R222_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.752e7630ee8efp+1022,0x1.2830b256373cap-1022,-0x1.2a623c4c2e033p-1,-0x1.31d8f2b4cf7f8p+1022,0x1.7dbee504720ffp-1022,-0x1.a118b633d725fp+1022,0x1.d9c61bcebb0bfp+1023};
double o=77;
TEST("R222_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.752e7630ee8efp+1022,0x1.2830b256373cap-1022,-0x1.2a623c4c2e033p-1,-0x1.31d8f2b4cf7f8p+1022,0x1.7dbee504720ffp-1022,-0x1.a118b633d725fp+1022,0x1.d9c61bcebb0bfp+1023};
double o=77;
TEST("R222_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.e7ddb7aaeaa26p+0,-0x1.68de035d70d4bp-1,-0x1.4bb7bf417831ep-1021};
double b[]={0x1.dff00abc04186p+0,-0x1.52e55cde0c0f6p+1023,-0x1.e6854ed03fdc4p+187};
double o=77;
TEST("R223_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ddb871f32c4b5p+1022)));
}
{
double a[]={0x1.e7ddb7aaeaa26p+0,-0x1.68de035d70d4bp-1,-0x1.4bb7bf417831ep-1021};
double b[]={0x1.dff00abc04186p+0,-0x1.52e55cde0c0f6p+1023,-0x1.e6854ed03fdc4p+187};
double o=77;
TEST("R223_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.52e55cde0c0f6p+1023)));
}
{
double a[]={0x1.e7ddb7aaeaa26p+0,-0x1.68de035d70d4bp-1,-0x1.4bb7bf417831ep-1021};
double o=77;
TEST("R223_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0414df14427cdp+1)));
}
{
double a[]={0x1.e7ddb7aaeaa26p+0,-0x1.68de035d70d4bp-1,-0x1.4bb7bf417831ep-1021};
double o=77;
TEST("R223_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4e265cacd1866p+1)));
}
{
double a[]={-0x1.33e16df362ecdp+975,-0x1.33e16df362ecdp+975,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R224_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.33e16df362ecdp+975,-0x1.33e16df362ecdp+975,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R224_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b368ad80950f4p+975)));
}
{
double a[]={-0x1.33e16df362ecdp+975,-0x1.33e16df362ecdp+975,0x1p+0};
double o=77;
TEST("R224_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b368ad80950f4p+975)));
}
{
double a[]={-0x1.33e16df362ecdp+975,-0x1.33e16df362ecdp+975,0x1p+0};
double o=77;
TEST("R224_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.33e16df362ecdp+976)));
}
{
double a[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double b[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double o=77;
TEST("R225_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double b[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double o=77;
TEST("R225_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double o=77;
TEST("R225_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8391c33cb5f2fp+951)));
}
{
double a[]={-0x1.285d9c0de34c3p+0,-0x1.5ba04049d966bp-1021,0x1.8c7b2ee1e440fp-1021,0x1.996a579485d5bp-1022,0x1.9d8712f3c48f5p-1,0x1.c3ca93105e251p-1022,0x1.8391c33cb5f2fp+951,-0x1.823a934db62afp-486};
double o=77;
TEST("R225_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8391c33cb5f2fp+951)));
}
{
double a[]={-0x1.b337634e059ccp-1,0x1.273a2c132ca60p+1023,0x1.959177f7709eap-1021,0x1.881bab743b2f4p+1023,-0x1.d1aa6e7b5e445p+1023,-0x1.f4d2ab24bf4f4p-1022,0x1.a0a4d415d6d22p+1023,-0x1.b4fea105c6c0dp+0};
double b[]={0x1.819b19dc22143p-1,0x1.2d22d4e43f92fp-1022,0x1.b523322d74ee6p-1022,0x1.a50c78187d642p+19,0x1.39ca69a06cbabp-1022,-0x1.0e758eab74699p-1,0x1.480967fbaf0adp-1022,-0x1.fdc874c240699p-1};
double o=77;
TEST("R226_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.b337634e059ccp-1,0x1.273a2c132ca60p+1023,0x1.959177f7709eap-1021,0x1.881bab743b2f4p+1023,-0x1.d1aa6e7b5e445p+1023,-0x1.f4d2ab24bf4f4p-1022,0x1.a0a4d415d6d22p+1023,-0x1.b4fea105c6c0dp+0};
double b[]={0x1.819b19dc22143p-1,0x1.2d22d4e43f92fp-1022,0x1.b523322d74ee6p-1022,0x1.a50c78187d642p+19,0x1.39ca69a06cbabp-1022,-0x1.0e758eab74699p-1,0x1.480967fbaf0adp-1022,-0x1.fdc874c240699p-1};
double o=77;
TEST("R226_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.b337634e059ccp-1,0x1.273a2c132ca60p+1023,0x1.959177f7709eap-1021,0x1.881bab743b2f4p+1023,-0x1.d1aa6e7b5e445p+1023,-0x1.f4d2ab24bf4f4p-1022,0x1.a0a4d415d6d22p+1023,-0x1.b4fea105c6c0dp+0};
double o=77;
TEST("R226_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.b337634e059ccp-1,0x1.273a2c132ca60p+1023,0x1.959177f7709eap-1021,0x1.881bab743b2f4p+1023,-0x1.d1aa6e7b5e445p+1023,-0x1.f4d2ab24bf4f4p-1022,0x1.a0a4d415d6d22p+1023,-0x1.b4fea105c6c0dp+0};
double o=77;
TEST("R226_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.84d1ed068ab69p-302,-0x1.5073ba9ee158ap-1};
double b[]={-0x1.9c59b04a65311p-1,-0x0.c9bcfe1115f7bp-1022};
double o=77;
TEST("R227_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.392509199fec3p-302)));
}
{
double a[]={0x1.84d1ed068ab69p-302,-0x1.5073ba9ee158ap-1};
double b[]={-0x1.9c59b04a65311p-1,-0x0.c9bcfe1115f7bp-1022};
double o=77;
TEST("R227_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0a191d41c9abcp+0)));
}
{
double a[]={0x1.84d1ed068ab69p-302,-0x1.5073ba9ee158ap-1};
double o=77;
TEST("R227_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5073ba9ee158ap-1)));
}
{
double a[]={0x1.84d1ed068ab69p-302,-0x1.5073ba9ee158ap-1};
double o=77;
TEST("R227_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5073ba9ee158ap-1)));
}
{
double a[]={0x1.5a4474c0d0319p-1022};
double b[]={-0x1.2be71fb091caap-1021};
double o=77;
TEST("R228_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x0.0p+0)));
}
{
double a[]={0x1.5a4474c0d0319p-1022};
double b[]={-0x1.2be71fb091caap-1021};
double o=77;
TEST("R228_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d9095a10f9e36p-1021)));
}
{
double a[]={0x1.5a4474c0d0319p-1022};
double o=77;
TEST("R228_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5a4474c0d0319p-1022)));
}
{
double a[]={0x1.5a4474c0d0319p-1022};
double o=77;
TEST("R228_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5a4474c0d0319p-1022)));
}
{
double a[]={0x1.736b518587e98p-1,0x1.8fe4a795caea6p+0};
double b[]={0x1.3458cab73d756p+1022,0x1.4a58c03fb0727p-241};
double o=77;
TEST("R229_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bf5df11536a12p+1021)));
}
{
double a[]={0x1.736b518587e98p-1,0x1.8fe4a795caea6p+0};
double b[]={0x1.3458cab73d756p+1022,0x1.4a58c03fb0727p-241};
double o=77;
TEST("R229_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3458cab73d756p+1022)));
}
{
double a[]={0x1.736b518587e98p-1,0x1.8fe4a795caea6p+0};
double o=77;
TEST("R229_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b8e93f1b33bd7p+0)));
}
{
double a[]={0x1.736b518587e98p-1,0x1.8fe4a795caea6p+0};
double o=77;
TEST("R229_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.24cd282c476f9p+1)));
}
{
double a[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double b[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double o=77;
TEST("R230_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double b[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double o=77;
TEST("R230_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double o=77;
TEST("R230_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.656966eac5620p+1022)));
}
{
double a[]={-0x1.6ac110baed061p-1022,-0x1.3baa5043de3f1p-1021,-0x1.656966eac5620p+1022};
double o=77;
TEST("R230_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.656966eac5620p+1022)));
}
{
double a[]={0x1.584be6483c184p-1022,0x1.584be6483c184p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R231_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.584be6483c184p-1022,0x1.584be6483c184p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R231_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.584be6483c184p-1022,0x1.584be6483c184p-1022,0x1p+0};
double o=77;
TEST("R231_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.584be6483c184p-1022,0x1.584be6483c184p-1022,0x1p+0};
double o=77;
TEST("R231_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.8dfb9d9111940p+0,0x1.484368972ac1bp-399,-0x1.c0771aa4026d5p-1,0x1.642a90a91cb8fp-1021};
double b[]={0x1.2976dc8ea3ceap+0,-0x1.bdbb011c8ba02p+1023,0x1.27bde8d15ab17p-1022,-0x1.f4e9657e9693bp-1022};
double o=77;
TEST("R232_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.1dc67bbc84c87p+625)));
}
{
double a[]={0x1.8dfb9d9111940p+0,0x1.484368972ac1bp-399,-0x1.c0771aa4026d5p-1,0x1.642a90a91cb8fp-1021};
double b[]={0x1.2976dc8ea3ceap+0,-0x1.bdbb011c8ba02p+1023,0x1.27bde8d15ab17p-1022,-0x1.f4e9657e9693bp-1022};
double o=77;
TEST("R232_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bdbb011c8ba02p+1023)));
}
{
double a[]={0x1.8dfb9d9111940p+0,0x1.484368972ac1bp-399,-0x1.c0771aa4026d5p-1,0x1.642a90a91cb8fp-1021};
double o=77;
TEST("R232_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c8ce083d78574p+0)));
}
{
double a[]={0x1.8dfb9d9111940p+0,0x1.484368972ac1bp-399,-0x1.c0771aa4026d5p-1,0x1.642a90a91cb8fp-1021};
double o=77;
TEST("R232_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.371b957189655p+1)));
}
{
double a[]={0x0.e52a940af29d6p-1022,0x1.613b3161ee119p+0,0x1.c99b1d49113ecp+0,0x1.3194fef07f906p+1022,0x1.cb64853af18bdp+1022,0x1.ce6d93bbbe321p-1,0x1.6f9b4c96f1b88p-1021};
double b[]={0x1.b9bb3c3cb0144p-1021,0x1.91eb3d5963a0fp+0,0x1.fd7caa7fcd1abp+1022,-0x1.36226c02dc95ep+1022,0x1.9b0315ebb70f3p+1022,-0x1.793ad68ca3413p+1022,-0x1.98dc89ac4041fp+1023};
double o=77;
TEST("R233_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.e52a940af29d6p-1022,0x1.613b3161ee119p+0,0x1.c99b1d49113ecp+0,0x1.3194fef07f906p+1022,0x1.cb64853af18bdp+1022,0x1.ce6d93bbbe321p-1,0x1.6f9b4c96f1b88p-1021};
double b[]={0x1.b9bb3c3cb0144p-1021,0x1.91eb3d5963a0fp+0,0x1.fd7caa7fcd1abp+1022,-0x1.36226c02dc95ep+1022,0x1.9b0315ebb70f3p+1022,-0x1.793ad68ca3413p+1022,-0x1.98dc89ac4041fp+1023};
double o=77;
TEST("R233_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x0.e52a940af29d6p-1022,0x1.613b3161ee119p+0,0x1.c99b1d49113ecp+0,0x1.3194fef07f906p+1022,0x1.cb64853af18bdp+1022,0x1.ce6d93bbbe321p-1,0x1.6f9b4c96f1b88p-1021};
double o=77;
TEST("R233_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.13df4b719fbc4p+1023)));
}
{
double a[]={0x0.e52a940af29d6p-1022,0x1.613b3161ee119p+0,0x1.c99b1d49113ecp+0,0x1.3194fef07f906p+1022,0x1.cb64853af18bdp+1022,0x1.ce6d93bbbe321p-1,0x1.6f9b4c96f1b88p-1021};
double o=77;
TEST("R233_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7e7cc215b88e2p+1023)));
}
{
double a[]={-0x1.24a150b903fa5p-1022,0x1.f73b4f700f7c0p+1022,-0x1.af20641586be4p-1022,0x1.1d4fe07ff9b48p+1023,0x0.514c7858e4117p-1022,-0x1.04bf53660fc43p-1021,0x1.c11bd08b5845bp-1021};
double b[]={-0x1.f2046c644a1bap-1021,0x1.310cb0d9db11dp+0,-0x1.4906083268243p-1021,0x1.9d1199da240c0p-1,0x1.2efe11f51dc2bp-1022,0x1.6e69b3becd178p-1,-0x1.44d019f92c838p-1};
double o=77;
TEST("R234_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.24a150b903fa5p-1022,0x1.f73b4f700f7c0p+1022,-0x1.af20641586be4p-1022,0x1.1d4fe07ff9b48p+1023,0x0.514c7858e4117p-1022,-0x1.04bf53660fc43p-1021,0x1.c11bd08b5845bp-1021};
double b[]={-0x1.f2046c644a1bap-1021,0x1.310cb0d9db11dp+0,-0x1.4906083268243p-1021,0x1.9d1199da240c0p-1,0x1.2efe11f51dc2bp-1022,0x1.6e69b3becd178p-1,-0x1.44d019f92c838p-1};
double o=77;
TEST("R234_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c69892e4e87bp+1023)));
}
{
double a[]={-0x1.24a150b903fa5p-1022,0x1.f73b4f700f7c0p+1022,-0x1.af20641586be4p-1022,0x1.1d4fe07ff9b48p+1023,0x0.514c7858e4117p-1022,-0x1.04bf53660fc43p-1021,0x1.c11bd08b5845bp-1021};
double o=77;
TEST("R234_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c69892e4e87bp+1023)));
}
{
double a[]={-0x1.24a150b903fa5p-1022,0x1.f73b4f700f7c0p+1022,-0x1.af20641586be4p-1022,0x1.1d4fe07ff9b48p+1023,0x0.514c7858e4117p-1022,-0x1.04bf53660fc43p-1021,0x1.c11bd08b5845bp-1021};
double o=77;
TEST("R234_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double b[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double o=77;
TEST("R235_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double b[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double o=77;
TEST("R235_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double o=77;
TEST("R235_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.691a161300b8ep+660)));
}
{
double a[]={-0x1.d1210a58f04e8p-1022,-0x1.691a161300b8ep+660,0x1.d33125cc6ee6ep+144,-0x1.8ceacf2d98acap+0};
double o=77;
TEST("R235_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.691a161300b8ep+660)));
}
{
double a[]={-0x1.ee16c869f27d9p-1021,0x1.c486cea3ba53cp+1023,-0x0.7f5e98d528521p-1022,0x1.95250f4af6d9fp+0,-0x1.2aba71d23de14p+0,-0x1.39ee957caf0f9p-1,0x1.efb29b33c523fp+1023,-0x1.78e8a225c06aap+0};
double b[]={0x1.811c8e2a76b9cp-1,0x1.fcf15722c2c41p+1022,-0x1.909196179038ap-1022,-0x1.52cf340169a66p-1022,-0x1.9729faaeb7f38p+1022,-0x1.9f0b65666a37fp+1022,-0x1.9ac8fc1662e1dp-1021,-0x1.95beb9240c98dp+0};
double o=77;
TEST("R236_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ee16c869f27d9p-1021,0x1.c486cea3ba53cp+1023,-0x0.7f5e98d528521p-1022,0x1.95250f4af6d9fp+0,-0x1.2aba71d23de14p+0,-0x1.39ee957caf0f9p-1,0x1.efb29b33c523fp+1023,-0x1.78e8a225c06aap+0};
double b[]={0x1.811c8e2a76b9cp-1,0x1.fcf15722c2c41p+1022,-0x1.909196179038ap-1022,-0x1.52cf340169a66p-1022,-0x1.9729faaeb7f38p+1022,-0x1.9f0b65666a37fp+1022,-0x1.9ac8fc1662e1dp-1021,-0x1.95beb9240c98dp+0};
double o=77;
TEST("R236_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ee16c869f27d9p-1021,0x1.c486cea3ba53cp+1023,-0x0.7f5e98d528521p-1022,0x1.95250f4af6d9fp+0,-0x1.2aba71d23de14p+0,-0x1.39ee957caf0f9p-1,0x1.efb29b33c523fp+1023,-0x1.78e8a225c06aap+0};
double o=77;
TEST("R236_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ee16c869f27d9p-1021,0x1.c486cea3ba53cp+1023,-0x0.7f5e98d528521p-1022,0x1.95250f4af6d9fp+0,-0x1.2aba71d23de14p+0,-0x1.39ee957caf0f9p-1,0x1.efb29b33c523fp+1023,-0x1.78e8a225c06aap+0};
double o=77;
TEST("R236_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.d7623e9d3bb60p-1,-0x1.f04421715686dp-866,-0x1.a2cb7228e77d5p-1021,0x1.97a353be9eb18p-458,0x1.e43bcb2c6ab4ap+1022,0x0.a1bd8c2b48715p-1022,-0x0.45d43725fe10bp-1022,0x1.0ae5f3b11b174p+0};
double b[]={0x1.d889d6958b46cp+1022,-0x0.3c7c15974feb2p-1022,-0x1.f82bf9673a68bp+0,0x1.0daee41016ce3p+1023,0x1.b26d0d11f1132p-1022,0x1.2d988900b25aep-1022,0x1.98dba1f686ec6p+0,-0x0.b7346ef1bb6b3p-1022};
double o=77;
TEST("R237_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.b30d7912729b8p+1022)));
}
{
double a[]={-0x1.d7623e9d3bb60p-1,-0x1.f04421715686dp-866,-0x1.a2cb7228e77d5p-1021,0x1.97a353be9eb18p-458,0x1.e43bcb2c6ab4ap+1022,0x0.a1bd8c2b48715p-1022,-0x0.45d43725fe10bp-1022,0x1.0ae5f3b11b174p+0};
double b[]={0x1.d889d6958b46cp+1022,-0x0.3c7c15974feb2p-1022,-0x1.f82bf9673a68bp+0,0x1.0daee41016ce3p+1023,0x1.b26d0d11f1132p-1022,0x1.2d988900b25aep-1022,0x1.98dba1f686ec6p+0,-0x0.b7346ef1bb6b3p-1022};
double o=77;
TEST("R237_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b0a2749f81866p+1023)));
}
{
double a[]={-0x1.d7623e9d3bb60p-1,-0x1.f04421715686dp-866,-0x1.a2cb7228e77d5p-1021,0x1.97a353be9eb18p-458,0x1.e43bcb2c6ab4ap+1022,0x0.a1bd8c2b48715p-1022,-0x0.45d43725fe10bp-1022,0x1.0ae5f3b11b174p+0};
double o=77;
TEST("R237_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e43bcb2c6ab4ap+1022)));
}
{
double a[]={-0x1.d7623e9d3bb60p-1,-0x1.f04421715686dp-866,-0x1.a2cb7228e77d5p-1021,0x1.97a353be9eb18p-458,0x1.e43bcb2c6ab4ap+1022,0x0.a1bd8c2b48715p-1022,-0x0.45d43725fe10bp-1022,0x1.0ae5f3b11b174p+0};
double o=77;
TEST("R237_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e43bcb2c6ab4ap+1022)));
}
{
double a[]={-0x1.45226b913cdfdp+1022,-0x1.45226b913cdfdp+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R238_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.45226b913cdfdp+1022,-0x1.45226b913cdfdp+1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R238_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cbcf3ef21b3cdp+1022)));
}
{
double a[]={-0x1.45226b913cdfdp+1022,-0x1.45226b913cdfdp+1022,0x1p+0};
double o=77;
TEST("R238_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cbcf3ef21b3cdp+1022)));
}
{
double a[]={-0x1.45226b913cdfdp+1022,-0x1.45226b913cdfdp+1022,0x1p+0};
double o=77;
TEST("R238_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.45226b913cdfdp+1023)));
}
{
double a[]={0x1.cf51e34c602b2p-1};
double b[]={0x1.54b44cc9c42bbp-1};
double o=77;
TEST("R239_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.344f89375d9e6p-1)));
}
{
double a[]={0x1.cf51e34c602b2p-1};
double b[]={0x1.54b44cc9c42bbp-1};
double o=77;
TEST("R239_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ea765a0a6ffdcp-3)));
}
{
double a[]={0x1.cf51e34c602b2p-1};
double o=77;
TEST("R239_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cf51e34c602b2p-1)));
}
{
double a[]={0x1.cf51e34c602b2p-1};
double o=77;
TEST("R239_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cf51e34c602b2p-1)));
}
{
double a[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double b[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double o=77;
TEST("R240_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double b[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double o=77;
TEST("R240_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double o=77;
TEST("R240_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bc2f3bcfaf6b3p+1023)));
}
{
double a[]={-0x1.bc2f3bcfaf6b3p+1023,0x1.b3c15bde6e65bp-1};
double o=77;
TEST("R240_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bc2f3bcfaf6b3p+1023)));
}
{
double a[]={0x1.57d885dca2558p+1023};
double b[]={-0x1.c533c3ff7eed0p+1022};
double o=77;
TEST("R241_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.57d885dca2558p+1023};
double b[]={-0x1.c533c3ff7eed0p+1022};
double o=77;
TEST("R241_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.57d885dca2558p+1023};
double o=77;
TEST("R241_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.57d885dca2558p+1023)));
}
{
double a[]={0x1.57d885dca2558p+1023};
double o=77;
TEST("R241_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.57d885dca2558p+1023)));
}
{
double a[]={-0x1.d0eb82048bb8cp+1022,-0x1.a28aa30ee16c3p+1022,-0x1.9d04e906439adp+0,0x0.7f44a1cc02c71p-1022,-0x1.2847d36e02157p-1022};
double b[]={0x1.bdd12476830f4p-1021,-0x1.0f7eec721add6p-1022,0x1.5f871853d99b7p-1022,-0x0.b2af004e89701p-1022,0x1.fc42ea9bdd337p+0};
double o=77;
TEST("R242_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.25da8864db3cdp+2)));
}
{
double a[]={-0x1.d0eb82048bb8cp+1022,-0x1.a28aa30ee16c3p+1022,-0x1.9d04e906439adp+0,0x0.7f44a1cc02c71p-1022,-0x1.2847d36e02157p-1022};
double b[]={0x1.bdd12476830f4p-1021,-0x1.0f7eec721add6p-1022,0x1.5f871853d99b7p-1022,-0x0.b2af004e89701p-1022,0x1.fc42ea9bdd337p+0};
double o=77;
TEST("R242_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.38c7e9c06fd76p+1023)));
}
{
double a[]={-0x1.d0eb82048bb8cp+1022,-0x1.a28aa30ee16c3p+1022,-0x1.9d04e906439adp+0,0x0.7f44a1cc02c71p-1022,-0x1.2847d36e02157p-1022};
double o=77;
TEST("R242_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.38c7e9c06fd76p+1023)));
}
{
double a[]={-0x1.d0eb82048bb8cp+1022,-0x1.a28aa30ee16c3p+1022,-0x1.9d04e906439adp+0,0x0.7f44a1cc02c71p-1022,-0x1.2847d36e02157p-1022};
double o=77;
TEST("R242_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b9bb1289b6928p+1023)));
}
{
double a[]={0x0.d96fbbaf66b43p-1022};
double b[]={-0x1.59c23c4348780p+1023};
double o=77;
TEST("R243_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.25ac8dcaf21d4p+1)));
}
{
double a[]={0x0.d96fbbaf66b43p-1022};
double b[]={-0x1.59c23c4348780p+1023};
double o=77;
TEST("R243_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.59c23c4348780p+1023)));
}
{
double a[]={0x0.d96fbbaf66b43p-1022};
double o=77;
TEST("R243_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.d96fbbaf66b43p-1022)));
}
{
double a[]={0x0.d96fbbaf66b43p-1022};
double o=77;
TEST("R243_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.d96fbbaf66b43p-1022)));
}
{
double a[]={-0x0.ba2363384713dp-1022,0x1.6fa7bd5a718cep-1,0x1.96b7e68a071eep-1021,0x1.7fdaa30a5ea04p+815,-0x1.f0041d7094d45p-1021,0x1.3075ed55359fep-1,0x1.fe59e5db779e2p+1022,0x1.515b4b4e983eap+1023};
double b[]={-0x1.61af6e4099105p+1023,-0x1.34e9684c71a62p+0,0x1.7494d522a71aap+1022,-0x1.7cfc96a7ae92ep-1021,-0x1.883c658c5a41cp+1022,0x1.ea24f84830cf3p-1,-0x1.94c309d86148dp-1022,-0x1.0488f5a01142ep-1022};
double o=77;
TEST("R244_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9c1fa241c75e4p+2)));
}
{
double a[]={-0x0.ba2363384713dp-1022,0x1.6fa7bd5a718cep-1,0x1.96b7e68a071eep-1021,0x1.7fdaa30a5ea04p+815,-0x1.f0041d7094d45p-1021,0x1.3075ed55359fep-1,0x1.fe59e5db779e2p+1022,0x1.515b4b4e983eap+1023};
double b[]={-0x1.61af6e4099105p+1023,-0x1.34e9684c71a62p+0,0x1.7494d522a71aap+1022,-0x1.7cfc96a7ae92ep-1021,-0x1.883c658c5a41cp+1022,0x1.ea24f84830cf3p-1,-0x1.94c309d86148dp-1022,-0x1.0488f5a01142ep-1022};
double o=77;
TEST("R244_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.ba2363384713dp-1022,0x1.6fa7bd5a718cep-1,0x1.96b7e68a071eep-1021,0x1.7fdaa30a5ea04p+815,-0x1.f0041d7094d45p-1021,0x1.3075ed55359fep-1,0x1.fe59e5db779e2p+1022,0x1.515b4b4e983eap+1023};
double o=77;
TEST("R244_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a6fe81b72ce74p+1023)));
}
{
double a[]={-0x0.ba2363384713dp-1022,0x1.6fa7bd5a718cep-1,0x1.96b7e68a071eep-1021,0x1.7fdaa30a5ea04p+815,-0x1.f0041d7094d45p-1021,0x1.3075ed55359fep-1,0x1.fe59e5db779e2p+1022,0x1.515b4b4e983eap+1023};
double o=77;
TEST("R244_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.5d7d89da74000p-1,0x1.5d7d89da74000p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R245_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.5d7d89da74000p-1,0x1.5d7d89da74000p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R245_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b6579176d1194p+0)));
}
{
double a[]={0x1.5d7d89da74000p-1,0x1.5d7d89da74000p-1,0x1p+0};
double o=77;
TEST("R245_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.63d1e19582880p+0)));
}
{
double a[]={0x1.5d7d89da74000p-1,0x1.5d7d89da74000p-1,0x1p+0};
double o=77;
TEST("R245_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.2ebec4ed3a000p+1)));
}
{
double a[]={0x1.0a4a1507d4645p-1,-0x1.e5ae6e969ab31p-1021,0x1.0c7b390a13381p+1023,0x1.688543f77ee52p-1021,0x1.356fb47df664ap+1023,-0x1.31de1f39ebb99p+0,0x1.9a1fb7a7f16ddp-1022,0x1.d9b0e57ee8951p-1022};
double b[]={-0x1.10e5149433bd4p+1022,0x1.5c802df7431bbp+0,-0x1.241e593421a36p+0,-0x1.d81ad564a3d37p-1,0x1.9c039adf1274ep-1022,0x1.f7a6da6c0f726p+0,-0x1.214bdd513dcc2p+1023,-0x1.6e6536d5cf250p-1};
double o=77;
TEST("R246_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.7953a10ef53b0p+1023)));
}
{
double a[]={0x1.0a4a1507d4645p-1,-0x1.e5ae6e969ab31p-1021,0x1.0c7b390a13381p+1023,0x1.688543f77ee52p-1021,0x1.356fb47df664ap+1023,-0x1.31de1f39ebb99p+0,0x1.9a1fb7a7f16ddp-1022,0x1.d9b0e57ee8951p-1022};
double b[]={-0x1.10e5149433bd4p+1022,0x1.5c802df7431bbp+0,-0x1.241e593421a36p+0,-0x1.d81ad564a3d37p-1,0x1.9c039adf1274ep-1022,0x1.f7a6da6c0f726p+0,-0x1.214bdd513dcc2p+1023,-0x1.6e6536d5cf250p-1};
double o=77;
TEST("R246_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.0a4a1507d4645p-1,-0x1.e5ae6e969ab31p-1021,0x1.0c7b390a13381p+1023,0x1.688543f77ee52p-1021,0x1.356fb47df664ap+1023,-0x1.31de1f39ebb99p+0,0x1.9a1fb7a7f16ddp-1022,0x1.d9b0e57ee8951p-1022};
double o=77;
TEST("R246_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.99aca2fb81a0dp+1023)));
}
{
double a[]={0x1.0a4a1507d4645p-1,-0x1.e5ae6e969ab31p-1021,0x1.0c7b390a13381p+1023,0x1.688543f77ee52p-1021,0x1.356fb47df664ap+1023,-0x1.31de1f39ebb99p+0,0x1.9a1fb7a7f16ddp-1022,0x1.d9b0e57ee8951p-1022};
double o=77;
TEST("R246_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.17da5ceed9f02p+216,-0x1.cac5a962ac37dp-1022,-0x1.23946e97f964dp-1,-0x1.cad60793853d6p-1,-0x1.88b86630f5536p-1,-0x1.96564d1bc9558p+0,0x1.5429c2ebae18dp-1021};
double b[]={0x1.c63a019b7d167p-1021,-0x1.cc06663b133e2p+487,-0x0.8f4460fe7f24dp-1022,0x1.0e775f88443bcp-1021,-0x1.d461df867a6aap-1,0x1.57c4af5fbfe81p+1022,0x1.df3266eb6d133p+255};
double o=77;
TEST("R247_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.10d2e8e01eaf8p+1023)));
}
{
double a[]={0x1.17da5ceed9f02p+216,-0x1.cac5a962ac37dp-1022,-0x1.23946e97f964dp-1,-0x1.cad60793853d6p-1,-0x1.88b86630f5536p-1,-0x1.96564d1bc9558p+0,0x1.5429c2ebae18dp-1021};
double b[]={0x1.c63a019b7d167p-1021,-0x1.cc06663b133e2p+487,-0x0.8f4460fe7f24dp-1022,0x1.0e775f88443bcp-1021,-0x1.d461df867a6aap-1,0x1.57c4af5fbfe81p+1022,0x1.df3266eb6d133p+255};
double o=77;
TEST("R247_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.57c4af5fbfe81p+1022)));
}
{
double a[]={0x1.17da5ceed9f02p+216,-0x1.cac5a962ac37dp-1022,-0x1.23946e97f964dp-1,-0x1.cad60793853d6p-1,-0x1.88b86630f5536p-1,-0x1.96564d1bc9558p+0,0x1.5429c2ebae18dp-1021};
double o=77;
TEST("R247_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.17da5ceed9f02p+216)));
}
{
double a[]={0x1.17da5ceed9f02p+216,-0x1.cac5a962ac37dp-1022,-0x1.23946e97f964dp-1,-0x1.cad60793853d6p-1,-0x1.88b86630f5536p-1,-0x1.96564d1bc9558p+0,0x1.5429c2ebae18dp-1021};
double o=77;
TEST("R247_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.17da5ceed9f02p+216)));
}
{
double a[]={-0x1.3a4017cf3b494p-1,0x1.dcace722710fep-1022,-0x1.edec5107214d3p-1};
double b[]={-0x0.0f53a2aec6334p-1022,-0x0.2081162585fa7p-1022,-0x1.20c1551549e2dp+576};
double o=77;
TEST("R248_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.168f6f3cd2d78p+576)));
}
{
double a[]={-0x1.3a4017cf3b494p-1,0x1.dcace722710fep-1022,-0x1.edec5107214d3p-1};
double b[]={-0x0.0f53a2aec6334p-1022,-0x0.2081162585fa7p-1022,-0x1.20c1551549e2dp+576};
double o=77;
TEST("R248_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.20c1551549e2dp+576)));
}
{
double a[]={-0x1.3a4017cf3b494p-1,0x1.dcace722710fep-1022,-0x1.edec5107214d3p-1};
double o=77;
TEST("R248_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.24b567b9d988cp+0)));
}
{
double a[]={-0x1.3a4017cf3b494p-1,0x1.dcace722710fep-1022,-0x1.edec5107214d3p-1};
double o=77;
TEST("R248_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9416346b2e4b4p+0)));
}
{
double a[]={-0x1.a5bbb879c0141p-1,0x1.548b4c4f70380p+1023};
double b[]={-0x0.3f8c510ce313cp-1022,-0x1.87588ff20194dp-735};
double o=77;
TEST("R249_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.044b4875a68e9p+289)));
}
{
double a[]={-0x1.a5bbb879c0141p-1,0x1.548b4c4f70380p+1023};
double b[]={-0x0.3f8c510ce313cp-1022,-0x1.87588ff20194dp-735};
double o=77;
TEST("R249_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.548b4c4f70380p+1023)));
}
{
double a[]={-0x1.a5bbb879c0141p-1,0x1.548b4c4f70380p+1023};
double o=77;
TEST("R249_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.548b4c4f70380p+1023)));
}
{
double a[]={-0x1.a5bbb879c0141p-1,0x1.548b4c4f70380p+1023};
double o=77;
TEST("R249_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.548b4c4f70380p+1023)));
}
{
double a[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double b[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double o=77;
TEST("R250_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double b[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double o=77;
TEST("R250_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double o=77;
TEST("R250_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0086cda198a41p+1023)));
}
{
double a[]={-0x1.953a95fa45a26p+1022,0x1.24c25560e3f5cp+572,-0x1.b8cf4deb8d6a0p-1021,0x1.3aa9daa2ff949p+1022,0x1.3c3d847fdbe9ep-1022,-0x1.2151bf5f32a28p-1022,0x1.9bb79b8915d43p+0,0x1.0be0a2470c6b7p+375};
double o=77;
TEST("R250_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.67f2384ea29b8p+1023)));
}
{
double a[]={0x1.2c96ad11930cap-1,0x1.f1d9a48bcb600p-1021,-0x1.c6bc1e3ef1380p+1023,-0x1.464ab84c59175p+1023,-0x1.796fe5bb6e7efp+509,-0x1.cabbffbf1dc5bp+323,-0x1.27a31427bf495p-1021};
double b[]={0x1.27da1536c865cp+0,-0x1.1eca1d35d033ap+1023,-0x1.5764c06c28d12p+249,0x1.cda8ec34b585fp+1022,-0x1.c044900b0076dp-244,0x1.7b4f429a8994ep-1,0x1.c06db5e63f6f8p+0};
double o=77;
TEST("R251_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2c96ad11930cap-1,0x1.f1d9a48bcb600p-1021,-0x1.c6bc1e3ef1380p+1023,-0x1.464ab84c59175p+1023,-0x1.796fe5bb6e7efp+509,-0x1.cabbffbf1dc5bp+323,-0x1.27a31427bf495p-1021};
double b[]={0x1.27da1536c865cp+0,-0x1.1eca1d35d033ap+1023,-0x1.5764c06c28d12p+249,0x1.cda8ec34b585fp+1022,-0x1.c044900b0076dp-244,0x1.7b4f429a8994ep-1,0x1.c06db5e63f6f8p+0};
double o=77;
TEST("R251_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2c96ad11930cap-1,0x1.f1d9a48bcb600p-1021,-0x1.c6bc1e3ef1380p+1023,-0x1.464ab84c59175p+1023,-0x1.796fe5bb6e7efp+509,-0x1.cabbffbf1dc5bp+323,-0x1.27a31427bf495p-1021};
double o=77;
TEST("R251_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2c96ad11930cap-1,0x1.f1d9a48bcb600p-1021,-0x1.c6bc1e3ef1380p+1023,-0x1.464ab84c59175p+1023,-0x1.796fe5bb6e7efp+509,-0x1.cabbffbf1dc5bp+323,-0x1.27a31427bf495p-1021};
double o=77;
TEST("R251_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.fdbfea92a01f0p-1,0x1.fdbfea92a01f0p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R252_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.fdbfea92a01f0p-1,0x1.fdbfea92a01f0p-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R252_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fee0467cff444p+0)));
}
{
double a[]={0x1.fdbfea92a01f0p-1,0x1.fdbfea92a01f0p-1,0x1p+0};
double o=77;
TEST("R252_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ba1b52f1c5511p+0)));
}
{
double a[]={0x1.fdbfea92a01f0p-1,0x1.fdbfea92a01f0p-1,0x1p+0};
double o=77;
TEST("R252_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7edff549500f8p+1)));
}
{
double a[]={-0x1.f1f9d29af8782p-1021,-0x1.b91ab2c704796p+1022,0x1.8428b1b236a1cp-1021,-0x1.6c64bf77dd576p-413,-0x1.c61e403d5c66ep+1022,-0x0.265d62ac2aa14p-1022};
double b[]={0x1.32936abb003aep-1021,-0x1.c7d076464337cp+462,0x1.7441dc575e1a0p+0,-0x1.4320cbdad0501p-1022,-0x1.52228489b50f7p-1,0x1.ca33cfe069940p-461};
double o=77;
TEST("R253_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.f1f9d29af8782p-1021,-0x1.b91ab2c704796p+1022,0x1.8428b1b236a1cp-1021,-0x1.6c64bf77dd576p-413,-0x1.c61e403d5c66ep+1022,-0x0.265d62ac2aa14p-1022};
double b[]={0x1.32936abb003aep-1021,-0x1.c7d076464337cp+462,0x1.7441dc575e1a0p+0,-0x1.4320cbdad0501p-1022,-0x1.52228489b50f7p-1,0x1.ca33cfe069940p-461};
double o=77;
TEST("R253_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3c8ad93507328p+1023)));
}
{
double a[]={-0x1.f1f9d29af8782p-1021,-0x1.b91ab2c704796p+1022,0x1.8428b1b236a1cp-1021,-0x1.6c64bf77dd576p-413,-0x1.c61e403d5c66ep+1022,-0x0.265d62ac2aa14p-1022};
double o=77;
TEST("R253_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3c8ad93507328p+1023)));
}
{
double a[]={-0x1.f1f9d29af8782p-1021,-0x1.b91ab2c704796p+1022,0x1.8428b1b236a1cp-1021,-0x1.6c64bf77dd576p-413,-0x1.c61e403d5c66ep+1022,-0x0.265d62ac2aa14p-1022};
double o=77;
TEST("R253_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.bf9c798230702p+1023)));
}
{
double a[]={-0x1.873363edb72bap+1022,0x1.14d73ebc74e51p+0,0x0.87c3d9e39b658p-1022,-0x1.2b4af8666c180p-1021,-0x1.097f275bcb1b8p-1};
double b[]={0x0.b9a5da941d18ap-1022,0x1.66619f08326e0p+1023,-0x1.3a1cfa4c411f2p+665,-0x1.1da17f65c6e42p+0,-0x1.2322531cca955p+1023};
double o=77;
TEST("R254_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.873363edb72bap+1022,0x1.14d73ebc74e51p+0,0x0.87c3d9e39b658p-1022,-0x1.2b4af8666c180p-1021,-0x1.097f275bcb1b8p-1};
double b[]={0x0.b9a5da941d18ap-1022,0x1.66619f08326e0p+1023,-0x1.3a1cfa4c411f2p+665,-0x1.1da17f65c6e42p+0,-0x1.2322531cca955p+1023};
double o=77;
TEST("R254_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f57420c6857adp+1023)));
}
{
double a[]={-0x1.873363edb72bap+1022,0x1.14d73ebc74e51p+0,0x0.87c3d9e39b658p-1022,-0x1.2b4af8666c180p-1021,-0x1.097f275bcb1b8p-1};
double o=77;
TEST("R254_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.873363edb72bap+1022)));
}
{
double a[]={-0x1.873363edb72bap+1022,0x1.14d73ebc74e51p+0,0x0.87c3d9e39b658p-1022,-0x1.2b4af8666c180p-1021,-0x1.097f275bcb1b8p-1};
double o=77;
TEST("R254_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.873363edb72bap+1022)));
}
{
double a[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double b[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double o=77;
TEST("R255_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double b[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double o=77;
TEST("R255_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double o=77;
TEST("R255_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c0999c32e35d3p+1022)));
}
{
double a[]={-0x0.8d6390d899d07p-1022,0x1.c0999c32e35d3p+1022};
double o=77;
TEST("R255_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c0999c32e35d3p+1022)));
}
{
double a[]={-0x1.4f2321c2ff3eap+0,0x1.dfedb4ea141afp-1022,0x1.5634c59ec0582p+1022,-0x1.21953da5f9902p+1022,-0x0.97bcd7db413f8p-1022,0x1.9ad28dfda5d1cp+0};
double b[]={-0x1.6e418eb605994p+1022,0x1.a57aec334af2ep-1022,0x1.e04885a910406p+1023,0x1.2c2251bbf3f66p+0,0x1.3b213cdb7f5fdp-1021,0x1.dac2065b52681p-1};
double o=77;
TEST("R256_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.4f2321c2ff3eap+0,0x1.dfedb4ea141afp-1022,0x1.5634c59ec0582p+1022,-0x1.21953da5f9902p+1022,-0x0.97bcd7db413f8p-1022,0x1.9ad28dfda5d1cp+0};
double b[]={-0x1.6e418eb605994p+1022,0x1.a57aec334af2ep-1022,0x1.e04885a910406p+1023,0x1.2c2251bbf3f66p+0,0x1.3b213cdb7f5fdp-1021,0x1.dac2065b52681p-1};
double o=77;
TEST("R256_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.836b0f3161d0dp+1023)));
}
{
double a[]={-0x1.4f2321c2ff3eap+0,0x1.dfedb4ea141afp-1022,0x1.5634c59ec0582p+1022,-0x1.21953da5f9902p+1022,-0x0.97bcd7db413f8p-1022,0x1.9ad28dfda5d1cp+0};
double o=77;
TEST("R256_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c04a12c237180p+1022)));
}
{
double a[]={-0x1.4f2321c2ff3eap+0,0x1.dfedb4ea141afp-1022,0x1.5634c59ec0582p+1022,-0x1.21953da5f9902p+1022,-0x0.97bcd7db413f8p-1022,0x1.9ad28dfda5d1cp+0};
double o=77;
TEST("R256_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.3be501a25cf42p+1023)));
}
{
double a[]={0x1.c9d9896b805bap-1022,0x1.8937fe2c7f5dcp+1022,-0x1.577e5dd89e9e5p-1022,0x1.f4271da98c512p-1022,-0x1.14de020193b89p-1};
double b[]={0x1.830527f8c05c9p+808,-0x1.3698e8941016ap-1,-0x1.b666fb286a4ecp-1021,0x1.7d82948199081p+0,0x1.82d2bc2fda82ep+1022};
double o=77;
TEST("R257_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.bfb7aa78e4552p+1022)));
}
{
double a[]={0x1.c9d9896b805bap-1022,0x1.8937fe2c7f5dcp+1022,-0x1.577e5dd89e9e5p-1022,0x1.f4271da98c512p-1022,-0x1.14de020193b89p-1};
double b[]={0x1.830527f8c05c9p+808,-0x1.3698e8941016ap-1,-0x1.b666fb286a4ecp-1021,0x1.7d82948199081p+0,0x1.82d2bc2fda82ep+1022};
double o=77;
TEST("R257_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.13cbb4f8f1f5fp+1023)));
}
{
double a[]={0x1.c9d9896b805bap-1022,0x1.8937fe2c7f5dcp+1022,-0x1.577e5dd89e9e5p-1022,0x1.f4271da98c512p-1022,-0x1.14de020193b89p-1};
double o=77;
TEST("R257_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8937fe2c7f5dcp+1022)));
}
{
double a[]={0x1.c9d9896b805bap-1022,0x1.8937fe2c7f5dcp+1022,-0x1.577e5dd89e9e5p-1022,0x1.f4271da98c512p-1022,-0x1.14de020193b89p-1};
double o=77;
TEST("R257_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8937fe2c7f5dcp+1022)));
}
{
double a[]={0x1.4a79eabc426abp-1021,0x1.7cb8123e82454p-1021,0x1.ffac17ae6d3bfp+1023,-0x1.a29641774818fp+1023};
double b[]={0x1.0a3c5f3606da4p-1022,0x1.285f46576b90cp-1,-0x1.fbe01cfac4fedp-867,-0x1.53adfaa73359fp+0};
double o=77;
TEST("R258_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.4a79eabc426abp-1021,0x1.7cb8123e82454p-1021,0x1.ffac17ae6d3bfp+1023,-0x1.a29641774818fp+1023};
double b[]={0x1.0a3c5f3606da4p-1022,0x1.285f46576b90cp-1,-0x1.fbe01cfac4fedp-867,-0x1.53adfaa73359fp+0};
double o=77;
TEST("R258_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.4a79eabc426abp-1021,0x1.7cb8123e82454p-1021,0x1.ffac17ae6d3bfp+1023,-0x1.a29641774818fp+1023};
double o=77;
TEST("R258_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.4a79eabc426abp-1021,0x1.7cb8123e82454p-1021,0x1.ffac17ae6d3bfp+1023,-0x1.a29641774818fp+1023};
double o=77;
TEST("R258_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ca513fd8ed7d4p+416,-0x1.ca513fd8ed7d4p+416,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R259_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.ca513fd8ed7d4p+416,-0x1.ca513fd8ed7d4p+416,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R259_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.44144ed18c6f1p+417)));
}
{
double a[]={-0x1.ca513fd8ed7d4p+416,-0x1.ca513fd8ed7d4p+416,0x1p+0};
double o=77;
TEST("R259_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.44144ed18c6f1p+417)));
}
{
double a[]={-0x1.ca513fd8ed7d4p+416,-0x1.ca513fd8ed7d4p+416,0x1p+0};
double o=77;
TEST("R259_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ca513fd8ed7d4p+417)));
}
{
double a[]={0x1.116968293d604p-708};
double b[]={0x1.116968293d604p-708};
double o=77;
TEST("R260_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.116968293d604p-708};
double b[]={0x1.116968293d604p-708};
double o=77;
TEST("R260_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.116968293d604p-708};
double o=77;
TEST("R260_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.116968293d604p-708)));
}
{
double a[]={0x1.116968293d604p-708};
double o=77;
TEST("R260_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.116968293d604p-708)));
}
{
double a[]={-0x1.dd90c5cf5043ep+307,0x1.e8c4acbb13030p-1022,0x0.85f9a5da4ac4bp-1022,-0x0.f905b938009ccp-1022,0x1.f60e90c6a06fap+1022,0x1.d3d660cd0a74ep-1022,-0x1.f9c94a5ddf60ap+1023,-0x0.ea292e9a75856p-1022};
double b[]={-0x1.0d91cccfd9a47p+1022,0x1.9bdef325fb11ap+1022,-0x1.6f90391b9d3f8p-1,-0x1.8c95fa6a50dffp-1021,-0x1.2d5bb3ed991b0p-1022,0x1.0e4bb74d5ac42p-1022,0x1.658ee68db1205p+881,0x1.f38b8a680a646p+1023};
double o=77;
TEST("R261_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.dd90c5cf5043ep+307,0x1.e8c4acbb13030p-1022,0x0.85f9a5da4ac4bp-1022,-0x0.f905b938009ccp-1022,0x1.f60e90c6a06fap+1022,0x1.d3d660cd0a74ep-1022,-0x1.f9c94a5ddf60ap+1023,-0x0.ea292e9a75856p-1022};
double b[]={-0x1.0d91cccfd9a47p+1022,0x1.9bdef325fb11ap+1022,-0x1.6f90391b9d3f8p-1,-0x1.8c95fa6a50dffp-1021,-0x1.2d5bb3ed991b0p-1022,0x1.0e4bb74d5ac42p-1022,0x1.658ee68db1205p+881,0x1.f38b8a680a646p+1023};
double o=77;
TEST("R261_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.dd90c5cf5043ep+307,0x1.e8c4acbb13030p-1022,0x0.85f9a5da4ac4bp-1022,-0x0.f905b938009ccp-1022,0x1.f60e90c6a06fap+1022,0x1.d3d660cd0a74ep-1022,-0x1.f9c94a5ddf60ap+1023,-0x0.ea292e9a75856p-1022};
double o=77;
TEST("R261_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.dd90c5cf5043ep+307,0x1.e8c4acbb13030p-1022,0x0.85f9a5da4ac4bp-1022,-0x0.f905b938009ccp-1022,0x1.f60e90c6a06fap+1022,0x1.d3d660cd0a74ep-1022,-0x1.f9c94a5ddf60ap+1023,-0x0.ea292e9a75856p-1022};
double o=77;
TEST("R261_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ed8df6757dc6cp+1023,-0x0.7be6c20fe48dep-1022,-0x1.daadddfc2837ap+0};
double b[]={0x1.fb8018a60f109p-1022,0x1.8958e60e8ecfep+1022,0x1.68e2747a9c539p-1};
double o=77;
TEST("R262_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.363a5693b297fp+3)));
}
{
double a[]={-0x1.ed8df6757dc6cp+1023,-0x0.7be6c20fe48dep-1022,-0x1.daadddfc2837ap+0};
double b[]={0x1.fb8018a60f109p-1022,0x1.8958e60e8ecfep+1022,0x1.68e2747a9c539p-1};
double o=77;
TEST("R262_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ed8df6757dc6cp+1023,-0x0.7be6c20fe48dep-1022,-0x1.daadddfc2837ap+0};
double o=77;
TEST("R262_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ed8df6757dc6cp+1023)));
}
{
double a[]={-0x1.ed8df6757dc6cp+1023,-0x0.7be6c20fe48dep-1022,-0x1.daadddfc2837ap+0};
double o=77;
TEST("R262_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ed8df6757dc6cp+1023)));
}
{
double a[]={-0x0.7aaa9bda6240fp-1022,0x1.cf34f6b5b5928p+0,-0x1.f6d70609e8636p-555,-0x1.8b5cc3a28c878p+197,0x1.c6b0f5e6f0d84p-1022};
double b[]={-0x1.507f7a5209b92p-1022,0x1.eab3bd6885e4cp+1023,-0x0.374304d41b38dp-1022,-0x1.42f803f23de67p+1023,0x0.cfce121560a7fp-1022};
double o=77;
TEST("R263_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.7aaa9bda6240fp-1022,0x1.cf34f6b5b5928p+0,-0x1.f6d70609e8636p-555,-0x1.8b5cc3a28c878p+197,0x1.c6b0f5e6f0d84p-1022};
double b[]={-0x1.507f7a5209b92p-1022,0x1.eab3bd6885e4cp+1023,-0x0.374304d41b38dp-1022,-0x1.42f803f23de67p+1023,0x0.cfce121560a7fp-1022};
double o=77;
TEST("R263_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x0.7aaa9bda6240fp-1022,0x1.cf34f6b5b5928p+0,-0x1.f6d70609e8636p-555,-0x1.8b5cc3a28c878p+197,0x1.c6b0f5e6f0d84p-1022};
double o=77;
TEST("R263_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8b5cc3a28c878p+197)));
}
{
double a[]={-0x0.7aaa9bda6240fp-1022,0x1.cf34f6b5b5928p+0,-0x1.f6d70609e8636p-555,-0x1.8b5cc3a28c878p+197,0x1.c6b0f5e6f0d84p-1022};
double o=77;
TEST("R263_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.8b5cc3a28c878p+197)));
}
{
double a[]={0x0.7a41a3f42e690p-1022,0x1.732205d2fa36bp-434};
double b[]={0x1.cdcc31b71676ep+1023,-0x1.c7228aea7ab76p+0};
double o=77;
TEST("R264_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b9137096bc60dp+0)));
}
{
double a[]={0x0.7a41a3f42e690p-1022,0x1.732205d2fa36bp-434};
double b[]={0x1.cdcc31b71676ep+1023,-0x1.c7228aea7ab76p+0};
double o=77;
TEST("R264_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.cdcc31b71676ep+1023)));
}
{
double a[]={0x0.7a41a3f42e690p-1022,0x1.732205d2fa36bp-434};
double o=77;
TEST("R264_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.732205d2fa36bp-434)));
}
{
double a[]={0x0.7a41a3f42e690p-1022,0x1.732205d2fa36bp-434};
double o=77;
TEST("R264_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.732205d2fa36bp-434)));
}
{
double a[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double b[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double o=77;
TEST("R265_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.069bcabcdba22p+0)));
}
{
double a[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double b[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double o=77;
TEST("R265_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double o=77;
TEST("R265_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.034881951bc23p+0)));
}
{
double a[]={-0x1.92298a822c816p-1,-0x1.dc358baa7571ap-1021,-0x1.c3bc96a30af4bp-1022,-0x1.4760e4cee3fe2p-1};
double o=77;
TEST("R265_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6cc537a8883fcp+0)));
}
{
double a[]={-0x1.e6820a5739203p+1023,-0x1.e6820a5739203p+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R266_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.e6820a5739203p+1023,-0x1.e6820a5739203p+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R266_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e6820a5739203p+1023,-0x1.e6820a5739203p+1023,0x1p+0};
double o=77;
TEST("R266_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.e6820a5739203p+1023,-0x1.e6820a5739203p+1023,0x1p+0};
double o=77;
TEST("R266_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.8c012160a5303p-514,0x1.3b94874b5e0e2p-1022,-0x1.fa03f75b99ae3p+0};
double b[]={0x1.b721f250a7134p+0,0x1.361d5706477fcp+1023,-0x1.06b01db3f01a1p+0};
double o=77;
TEST("R267_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.40f40e9de2ad4p+2)));
}
{
double a[]={-0x1.8c012160a5303p-514,0x1.3b94874b5e0e2p-1022,-0x1.fa03f75b99ae3p+0};
double b[]={0x1.b721f250a7134p+0,0x1.361d5706477fcp+1023,-0x1.06b01db3f01a1p+0};
double o=77;
TEST("R267_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.361d5706477fcp+1023)));
}
{
double a[]={-0x1.8c012160a5303p-514,0x1.3b94874b5e0e2p-1022,-0x1.fa03f75b99ae3p+0};
double o=77;
TEST("R267_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fa03f75b99ae3p+0)));
}
{
double a[]={-0x1.8c012160a5303p-514,0x1.3b94874b5e0e2p-1022,-0x1.fa03f75b99ae3p+0};
double o=77;
TEST("R267_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fa03f75b99ae3p+0)));
}
{
double a[]={0x0.ec24bcc6be2b3p-1022,-0x1.a5ad3e78829dfp-1022,0x1.cfbf4ec3de93ep+0,-0x1.e95a53f9ef922p+0,0x1.0d5dcfa8bed92p-1021,-0x1.9e5ff0160bec2p-1021};
double b[]={0x1.84fe25692c21cp-1022,-0x1.fca93cd9825ffp+1023,0x0.a4a78fe5c04bdp-1022,-0x1.13c966e477b25p-1022,-0x0.61a0c90325accp-1022,-0x1.38ed060d4c68ep-1021};
double o=77;
TEST("R268_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2ed45c820fefp+2)));
}
{
double a[]={0x0.ec24bcc6be2b3p-1022,-0x1.a5ad3e78829dfp-1022,0x1.cfbf4ec3de93ep+0,-0x1.e95a53f9ef922p+0,0x1.0d5dcfa8bed92p-1021,-0x1.9e5ff0160bec2p-1021};
double b[]={0x1.84fe25692c21cp-1022,-0x1.fca93cd9825ffp+1023,0x0.a4a78fe5c04bdp-1022,-0x1.13c966e477b25p-1022,-0x0.61a0c90325accp-1022,-0x1.38ed060d4c68ep-1021};
double o=77;
TEST("R268_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.fca93cd9825ffp+1023)));
}
{
double a[]={0x0.ec24bcc6be2b3p-1022,-0x1.a5ad3e78829dfp-1022,0x1.cfbf4ec3de93ep+0,-0x1.e95a53f9ef922p+0,0x1.0d5dcfa8bed92p-1021,-0x1.9e5ff0160bec2p-1021};
double o=77;
TEST("R268_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5117e716324e6p+1)));
}
{
double a[]={0x0.ec24bcc6be2b3p-1022,-0x1.a5ad3e78829dfp-1022,0x1.cfbf4ec3de93ep+0,-0x1.e95a53f9ef922p+0,0x1.0d5dcfa8bed92p-1021,-0x1.9e5ff0160bec2p-1021};
double o=77;
TEST("R268_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.dc8cd15ee7130p+1)));
}
{
double a[]={-0x1.ad73737f4be25p-1,-0x1.61c5a785e0154p-1,-0x1.f20d1d603e6abp-1021,0x0.b9df87f12f73ep-1022,-0x1.ac237516a7842p-861};
double b[]={0x1.9f47e6e970b2cp+1022,-0x1.b3b9a03dece45p-1021,-0x1.42aebca118904p+1023,0x1.d6246e9b596a4p+1022,0x0.f9a9514803acap-1022};
double o=77;
TEST("R269_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.5c53634edc9c6p+1022)));
}
{
double a[]={-0x1.ad73737f4be25p-1,-0x1.61c5a785e0154p-1,-0x1.f20d1d603e6abp-1021,0x0.b9df87f12f73ep-1022,-0x1.ac237516a7842p-861};
double b[]={0x1.9f47e6e970b2cp+1022,-0x1.b3b9a03dece45p-1021,-0x1.42aebca118904p+1023,0x1.d6246e9b596a4p+1022,0x0.f9a9514803acap-1022};
double o=77;
TEST("R269_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c1ff283360bd4p+1023)));
}
{
double a[]={-0x1.ad73737f4be25p-1,-0x1.61c5a785e0154p-1,-0x1.f20d1d603e6abp-1021,0x0.b9df87f12f73ep-1022,-0x1.ac237516a7842p-861};
double o=77;
TEST("R269_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.16336a69a4f78p+0)));
}
{
double a[]={-0x1.ad73737f4be25p-1,-0x1.61c5a785e0154p-1,-0x1.f20d1d603e6abp-1021,0x0.b9df87f12f73ep-1022,-0x1.ac237516a7842p-861};
double o=77;
TEST("R269_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.879c8d8295fbdp+0)));
}
{
double a[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double b[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double o=77;
TEST("R270_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double b[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double o=77;
TEST("R270_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double o=77;
TEST("R270_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.0fa8c29f05a5cp+0,-0x1.ecd2345bef324p+1022,-0x1.c927925fbf040p+1023,0x1.ed385a3e085a1p-1022};
double o=77;
TEST("R270_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.540350e5326c8p+1022,-0x1.38f04ad82e200p+440,0x1.a926fc608beb4p+0,-0x1.f432bba21f4d3p+1022,0x1.b3429f404fd26p+0,-0x1.2b8939e7b9698p+1023};
double b[]={-0x1.4a4e88415bdb2p+764,0x1.e5ebe04dc186cp-1022,-0x1.e6183637eec6bp-1022,-0x1.e794ce2a38f52p-1021,-0x1.5bd77e68407d6p-1,-0x1.ea401f6e92256p+1023};
double o=77;
TEST("R271_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.540350e5326c8p+1022,-0x1.38f04ad82e200p+440,0x1.a926fc608beb4p+0,-0x1.f432bba21f4d3p+1022,0x1.b3429f404fd26p+0,-0x1.2b8939e7b9698p+1023};
double b[]={-0x1.4a4e88415bdb2p+764,0x1.e5ebe04dc186cp-1022,-0x1.e6183637eec6bp-1022,-0x1.e794ce2a38f52p-1021,-0x1.5bd77e68407d6p-1,-0x1.ea401f6e92256p+1023};
double o=77;
TEST("R271_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.658644472c499p+1023)));
}
{
double a[]={-0x1.540350e5326c8p+1022,-0x1.38f04ad82e200p+440,0x1.a926fc608beb4p+0,-0x1.f432bba21f4d3p+1022,0x1.b3429f404fd26p+0,-0x1.2b8939e7b9698p+1023};
double o=77;
TEST("R271_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a9a5193f18842p+1023)));
}
{
double a[]={-0x1.540350e5326c8p+1022,-0x1.38f04ad82e200p+440,0x1.a926fc608beb4p+0,-0x1.f432bba21f4d3p+1022,0x1.b3429f404fd26p+0,-0x1.2b8939e7b9698p+1023};
double o=77;
TEST("R271_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.5de557b9930dcp+1022,0x1.c3d9f9e167af1p+1022,-0x1.7c274c155fe12p+1022};
double b[]={0x1.2bb0888d6bff2p+1023,-0x1.2036637b93291p-1,-0x1.14bda81147006p+1023};
double o=77;
TEST("R272_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.5de557b9930dcp+1022,0x1.c3d9f9e167af1p+1022,-0x1.7c274c155fe12p+1022};
double b[]={0x1.2bb0888d6bff2p+1023,-0x1.2036637b93291p-1,-0x1.14bda81147006p+1023};
double o=77;
TEST("R272_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.103cf3ef8b372p+1023)));
}
{
double a[]={0x1.5de557b9930dcp+1022,0x1.c3d9f9e167af1p+1022,-0x1.7c274c155fe12p+1022};
double o=77;
TEST("R272_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.5730459d5f31dp+1023)));
}
{
double a[]={0x1.5de557b9930dcp+1022,0x1.c3d9f9e167af1p+1022,-0x1.7c274c155fe12p+1022};
double o=77;
TEST("R272_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.161d9b3f6e37bp-1,-0x1.161d9b3f6e37bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R273_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.161d9b3f6e37bp-1,-0x1.161d9b3f6e37bp-1,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R273_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.9c00ab9696599p+0)));
}
{
double a[]={-0x1.161d9b3f6e37bp-1,-0x1.161d9b3f6e37bp-1,0x1p+0};
double o=77;
TEST("R273_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.42d0e41d492e1p+0)));
}
{
double a[]={-0x1.161d9b3f6e37bp-1,-0x1.161d9b3f6e37bp-1,0x1p+0};
double o=77;
TEST("R273_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0b0ecd9fb71bep+1)));
}
{
double a[]={-0x1.a38a84baf931ep-1};
double b[]={-0x1.316a6099bce12p-1};
double o=77;
TEST("R274_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.f4865dcd9d69bp-2)));
}
{
double a[]={-0x1.a38a84baf931ep-1};
double b[]={-0x1.316a6099bce12p-1};
double o=77;
TEST("R274_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c8809084f1430p-3)));
}
{
double a[]={-0x1.a38a84baf931ep-1};
double o=77;
TEST("R274_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a38a84baf931ep-1)));
}
{
double a[]={-0x1.a38a84baf931ep-1};
double o=77;
TEST("R274_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a38a84baf931ep-1)));
}
{
double a[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double b[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double o=77;
TEST("R275_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double b[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double o=77;
TEST("R275_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double o=77;
TEST("R275_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.790a5cd83c3aep-1021,-0x1.f011a360bf57fp+1023,-0x1.85b589461b178p+1023};
double o=77;
TEST("R275_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a2a9cec6b4425p-855,-0x1.37fd14b0a957ap+0,-0x1.05d81c4b801edp+1023,-0x1.a4118f6d19ffdp-1021,0x1.e48b420f59ba0p-1022,-0x1.a95be2c3ae471p-1};
double b[]={0x1.c416a50edcd8ep-1021,0x1.cb7e5b16ad776p+902,-0x0.cd277eeaaefd9p-1022,0x1.e0f4b0a10b9c6p+1022,-0x1.557dccb912b07p+1022,-0x1.5105685ad6debp+1023};
double o=77;
TEST("R276_dot",vmar_na_dot(V(a,6),V(b,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.17fd78d9a4d80p+1023)));
}
{
double a[]={-0x1.a2a9cec6b4425p-855,-0x1.37fd14b0a957ap+0,-0x1.05d81c4b801edp+1023,-0x1.a4118f6d19ffdp-1021,0x1.e48b420f59ba0p-1022,-0x1.a95be2c3ae471p-1};
double b[]={0x1.c416a50edcd8ep-1021,0x1.cb7e5b16ad776p+902,-0x0.cd277eeaaefd9p-1022,0x1.e0f4b0a10b9c6p+1022,-0x1.557dccb912b07p+1022,-0x1.5105685ad6debp+1023};
double o=77;
TEST("R276_distance",vmar_na_distance_l2(V(a,6),V(b,6),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.a2a9cec6b4425p-855,-0x1.37fd14b0a957ap+0,-0x1.05d81c4b801edp+1023,-0x1.a4118f6d19ffdp-1021,0x1.e48b420f59ba0p-1022,-0x1.a95be2c3ae471p-1};
double o=77;
TEST("R276_l2",vmar_na_norm_l2(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05d81c4b801edp+1023)));
}
{
double a[]={-0x1.a2a9cec6b4425p-855,-0x1.37fd14b0a957ap+0,-0x1.05d81c4b801edp+1023,-0x1.a4118f6d19ffdp-1021,0x1.e48b420f59ba0p-1022,-0x1.a95be2c3ae471p-1};
double o=77;
TEST("R276_l1",vmar_na_norm_l1(V(a,6),&o)==VMAR_NA_OK && (bits_equal(o,0x1.05d81c4b801edp+1023)));
}
{
double a[]={0x1.4e20597457a3fp-713,-0x0.1191f4316b1c4p-1022,0x1.846353aaed10fp+0,-0x1.4b4f578ba8aeep+1022,0x1.6adc779c51c97p-1};
double b[]={0x1.1d75803c1b801p-1021,0x1.25acf87e964d5p-223,-0x1.8bffb1ef4267ap-1022,-0x1.1473288b27ce0p-1021,-0x1.9dbac8f0c8fafp-1022};
double o=77;
TEST("R277_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.65c6937f62df6p+1)));
}
{
double a[]={0x1.4e20597457a3fp-713,-0x0.1191f4316b1c4p-1022,0x1.846353aaed10fp+0,-0x1.4b4f578ba8aeep+1022,0x1.6adc779c51c97p-1};
double b[]={0x1.1d75803c1b801p-1021,0x1.25acf87e964d5p-223,-0x1.8bffb1ef4267ap-1022,-0x1.1473288b27ce0p-1021,-0x1.9dbac8f0c8fafp-1022};
double o=77;
TEST("R277_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4b4f578ba8aeep+1022)));
}
{
double a[]={0x1.4e20597457a3fp-713,-0x0.1191f4316b1c4p-1022,0x1.846353aaed10fp+0,-0x1.4b4f578ba8aeep+1022,0x1.6adc779c51c97p-1};
double o=77;
TEST("R277_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4b4f578ba8aeep+1022)));
}
{
double a[]={0x1.4e20597457a3fp-713,-0x0.1191f4316b1c4p-1022,0x1.846353aaed10fp+0,-0x1.4b4f578ba8aeep+1022,0x1.6adc779c51c97p-1};
double o=77;
TEST("R277_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.4b4f578ba8aeep+1022)));
}
{
double a[]={0x1.4c68efd936f76p-1022,0x1.54165feedf700p-1021,-0x0.b815f74659e16p-1022,0x1.4743b2ff19cb1p+961,-0x1.8a22c8d1ba5a5p+1022,0x1.65acce1bf80c3p-1,0x1.46cfc1c9544a4p-1,-0x1.14e90563fe4fcp+1023};
double b[]={0x1.e9d6ee2fa1d3ap+1022,0x0.22fb3fbae7de8p-1022,-0x0.04aee23b7fa32p-1022,0x1.a14dbc19a73dap+0,0x0.3349eaf0fad4ep-1022,-0x1.e03e9b6979504p+173,0x1.36cde2c1c708cp+0,0x1.c8f3506be11acp-1021};
double o=77;
TEST("R278_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0abc5332714d2p+962)));
}
{
double a[]={0x1.4c68efd936f76p-1022,0x1.54165feedf700p-1021,-0x0.b815f74659e16p-1022,0x1.4743b2ff19cb1p+961,-0x1.8a22c8d1ba5a5p+1022,0x1.65acce1bf80c3p-1,0x1.46cfc1c9544a4p-1,-0x1.14e90563fe4fcp+1023};
double b[]={0x1.e9d6ee2fa1d3ap+1022,0x0.22fb3fbae7de8p-1022,-0x0.04aee23b7fa32p-1022,0x1.a14dbc19a73dap+0,0x0.3349eaf0fad4ep-1022,-0x1.e03e9b6979504p+173,0x1.36cde2c1c708cp+0,0x1.c8f3506be11acp-1021};
double o=77;
TEST("R278_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2ed980c75a63p+1023)));
}
{
double a[]={0x1.4c68efd936f76p-1022,0x1.54165feedf700p-1021,-0x0.b815f74659e16p-1022,0x1.4743b2ff19cb1p+961,-0x1.8a22c8d1ba5a5p+1022,0x1.65acce1bf80c3p-1,0x1.46cfc1c9544a4p-1,-0x1.14e90563fe4fcp+1023};
double o=77;
TEST("R278_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.53e0038ec172bp+1023)));
}
{
double a[]={0x1.4c68efd936f76p-1022,0x1.54165feedf700p-1021,-0x0.b815f74659e16p-1022,0x1.4743b2ff19cb1p+961,-0x1.8a22c8d1ba5a5p+1022,0x1.65acce1bf80c3p-1,0x1.46cfc1c9544a4p-1,-0x1.14e90563fe4fcp+1023};
double o=77;
TEST("R278_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d9fa69ccdb7cfp+1023)));
}
{
double a[]={0x1.e70abf7c1b0d6p+1022,0x1.0e056386c97c9p+0};
double b[]={0x1.f3a0846f2170ep-1021,0x1.2b5bf23ac1f28p-1022};
double o=77;
TEST("R279_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.db45aaf5c7281p+2)));
}
{
double a[]={0x1.e70abf7c1b0d6p+1022,0x1.0e056386c97c9p+0};
double b[]={0x1.f3a0846f2170ep-1021,0x1.2b5bf23ac1f28p-1022};
double o=77;
TEST("R279_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e70abf7c1b0d6p+1022)));
}
{
double a[]={0x1.e70abf7c1b0d6p+1022,0x1.0e056386c97c9p+0};
double o=77;
TEST("R279_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e70abf7c1b0d6p+1022)));
}
{
double a[]={0x1.e70abf7c1b0d6p+1022,0x1.0e056386c97c9p+0};
double o=77;
TEST("R279_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e70abf7c1b0d6p+1022)));
}
{
double a[]={0x1.7246f8b1bffd4p-1022,0x1.7246f8b1bffd4p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R280_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.7246f8b1bffd4p-1022,0x1.7246f8b1bffd4p-1022,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R280_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={0x1.7246f8b1bffd4p-1022,0x1.7246f8b1bffd4p-1022,0x1p+0};
double o=77;
TEST("R280_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.7246f8b1bffd4p-1022,0x1.7246f8b1bffd4p-1022,0x1p+0};
double o=77;
TEST("R280_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={0x1.12cb2428e666dp-1021,0x0.a9ca2cbc9e64ep-1022,-0x1.bd4deb133f5dbp-1,0x1.d09abc65756adp+685,0x1.f4a43b69e4d8fp-1022,0x1.ebc25e3e57564p+1023,-0x1.733a0e385dc39p+1022};
double b[]={0x1.fce96f4384031p+662,0x1.b75b33514bfbfp-1022,-0x1.7b87327361a8cp+1023,0x1.4766797ace81cp+0,0x1.af243812f02eep+1023,0x1.86b3b2bef55fep+724,-0x1.17ecbf615ca2ap+1023};
double o=77;
TEST("R281_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12cb2428e666dp-1021,0x0.a9ca2cbc9e64ep-1022,-0x1.bd4deb133f5dbp-1,0x1.d09abc65756adp+685,0x1.f4a43b69e4d8fp-1022,0x1.ebc25e3e57564p+1023,-0x1.733a0e385dc39p+1022};
double b[]={0x1.fce96f4384031p+662,0x1.b75b33514bfbfp-1022,-0x1.7b87327361a8cp+1023,0x1.4766797ace81cp+0,0x1.af243812f02eep+1023,0x1.86b3b2bef55fep+724,-0x1.17ecbf615ca2ap+1023};
double o=77;
TEST("R281_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12cb2428e666dp-1021,0x0.a9ca2cbc9e64ep-1022,-0x1.bd4deb133f5dbp-1,0x1.d09abc65756adp+685,0x1.f4a43b69e4d8fp-1022,0x1.ebc25e3e57564p+1023,-0x1.733a0e385dc39p+1022};
double o=77;
TEST("R281_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.12cb2428e666dp-1021,0x0.a9ca2cbc9e64ep-1022,-0x1.bd4deb133f5dbp-1,0x1.d09abc65756adp+685,0x1.f4a43b69e4d8fp-1022,0x1.ebc25e3e57564p+1023,-0x1.733a0e385dc39p+1022};
double o=77;
TEST("R281_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.23bd9443c687cp-1,0x1.fe415f458f7f1p+0};
double b[]={-0x0.2fad1e967e751p-1022,-0x1.b58857fc36417p+1022};
double o=77;
TEST("R282_dot",vmar_na_dot(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.b40aacdda3636p+1023)));
}
{
double a[]={-0x1.23bd9443c687cp-1,0x1.fe415f458f7f1p+0};
double b[]={-0x0.2fad1e967e751p-1022,-0x1.b58857fc36417p+1022};
double o=77;
TEST("R282_distance",vmar_na_distance_l2(V(a,2),V(b,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b58857fc36417p+1022)));
}
{
double a[]={-0x1.23bd9443c687cp-1,0x1.fe415f458f7f1p+0};
double o=77;
TEST("R282_l2",vmar_na_norm_l2(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0959239f87962p+1)));
}
{
double a[]={-0x1.23bd9443c687cp-1,0x1.fe415f458f7f1p+0};
double o=77;
TEST("R282_l1",vmar_na_norm_l1(V(a,2),&o)==VMAR_NA_OK && (bits_equal(o,0x1.481014b3b9618p+1)));
}
{
double a[]={0x1.0b6fc49ba033dp-1021,0x1.7da5a014be38fp+983,0x1.ba70b43b007a5p-1022};
double b[]={-0x1.0e79a716948a0p+0,0x1.75549333fc1d3p-1021,0x1.25259b8467614p-1021};
double o=77;
TEST("R283_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.164834052d5e6p-37)));
}
{
double a[]={0x1.0b6fc49ba033dp-1021,0x1.7da5a014be38fp+983,0x1.ba70b43b007a5p-1022};
double b[]={-0x1.0e79a716948a0p+0,0x1.75549333fc1d3p-1021,0x1.25259b8467614p-1021};
double o=77;
TEST("R283_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7da5a014be38fp+983)));
}
{
double a[]={0x1.0b6fc49ba033dp-1021,0x1.7da5a014be38fp+983,0x1.ba70b43b007a5p-1022};
double o=77;
TEST("R283_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7da5a014be38fp+983)));
}
{
double a[]={0x1.0b6fc49ba033dp-1021,0x1.7da5a014be38fp+983,0x1.ba70b43b007a5p-1022};
double o=77;
TEST("R283_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7da5a014be38fp+983)));
}
{
double a[]={0x1.f9a31bd626281p+1023,0x1.3085bccfbf625p+0,-0x1.5e1ed887d9a79p-1,0x1.88361fd0f88e9p+0,0x1.77a9cf04e465cp+1023,0x0.f815975b26f34p-1022,-0x1.89c34f611b362p+1023};
double b[]={-0x1.50fa046b62e46p+1022,0x1.2bf37d41ad0e0p-1022,0x1.171ece74f17fap+0,-0x1.4ae31458cb2c1p-1021,0x1.d443a8ce73baep+1023,0x1.c850219dd3aeap-1,0x1.c3d6511fde3f8p-1021};
double o=77;
TEST("R284_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f9a31bd626281p+1023,0x1.3085bccfbf625p+0,-0x1.5e1ed887d9a79p-1,0x1.88361fd0f88e9p+0,0x1.77a9cf04e465cp+1023,0x0.f815975b26f34p-1022,-0x1.89c34f611b362p+1023};
double b[]={-0x1.50fa046b62e46p+1022,0x1.2bf37d41ad0e0p-1022,0x1.171ece74f17fap+0,-0x1.4ae31458cb2c1p-1021,0x1.d443a8ce73baep+1023,0x1.c850219dd3aeap-1,0x1.c3d6511fde3f8p-1021};
double o=77;
TEST("R284_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f9a31bd626281p+1023,0x1.3085bccfbf625p+0,-0x1.5e1ed887d9a79p-1,0x1.88361fd0f88e9p+0,0x1.77a9cf04e465cp+1023,0x0.f815975b26f34p-1022,-0x1.89c34f611b362p+1023};
double o=77;
TEST("R284_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f9a31bd626281p+1023,0x1.3085bccfbf625p+0,-0x1.5e1ed887d9a79p-1,0x1.88361fd0f88e9p+0,0x1.77a9cf04e465cp+1023,0x0.f815975b26f34p-1022,-0x1.89c34f611b362p+1023};
double o=77;
TEST("R284_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double b[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double o=77;
TEST("R285_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double b[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double o=77;
TEST("R285_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double o=77;
TEST("R285_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.72eafbbe415eep+1022)));
}
{
double a[]={0x1.f0c8f785c0bb9p-1,-0x1.5488a4ace73efp+0,-0x1.9e54167c99347p+0,-0x1.72eafbbe415eep+1022,0x1.839557fb4d23cp-1021,-0x1.432b0df0d28adp-1022,0x1.3b12c9188ca02p-1021};
double o=77;
TEST("R285_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.72eafbbe415eep+1022)));
}
{
double a[]={-0x1.08281a099bce1p-499,-0x1.79395051eda46p-174,-0x0.eb0de97fe48cfp-1022,0x1.a2e8e77438bbbp+1022,-0x1.1ef2b6e38cd5cp+219,-0x1.6b6bedf777e79p+0,-0x1.f7bd92ac8640ap-563,-0x0.84b03b5e72febp-1022};
double b[]={-0x1.372f26eb1e189p-1022,0x1.3c4a3dfc5df5cp-1,0x1.8ba5e88a122cap+677,0x1.2003027c8e8a7p-466,0x1.951d7bc75116bp+1023,-0x0.4eedc5ed6df40p-1022,0x1.52181b5dea2a5p+0,-0x1.a9ec0c60a901fp-1};
double o=77;
TEST("R286_dot",vmar_na_dot(V(a,8),V(b,8),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.08281a099bce1p-499,-0x1.79395051eda46p-174,-0x0.eb0de97fe48cfp-1022,0x1.a2e8e77438bbbp+1022,-0x1.1ef2b6e38cd5cp+219,-0x1.6b6bedf777e79p+0,-0x1.f7bd92ac8640ap-563,-0x0.84b03b5e72febp-1022};
double b[]={-0x1.372f26eb1e189p-1022,0x1.3c4a3dfc5df5cp-1,0x1.8ba5e88a122cap+677,0x1.2003027c8e8a7p-466,0x1.951d7bc75116bp+1023,-0x0.4eedc5ed6df40p-1022,0x1.52181b5dea2a5p+0,-0x1.a9ec0c60a901fp-1};
double o=77;
TEST("R286_distance",vmar_na_distance_l2(V(a,8),V(b,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.c80f0f2ea0b42p+1023)));
}
{
double a[]={-0x1.08281a099bce1p-499,-0x1.79395051eda46p-174,-0x0.eb0de97fe48cfp-1022,0x1.a2e8e77438bbbp+1022,-0x1.1ef2b6e38cd5cp+219,-0x1.6b6bedf777e79p+0,-0x1.f7bd92ac8640ap-563,-0x0.84b03b5e72febp-1022};
double o=77;
TEST("R286_l2",vmar_na_norm_l2(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2e8e77438bbbp+1022)));
}
{
double a[]={-0x1.08281a099bce1p-499,-0x1.79395051eda46p-174,-0x0.eb0de97fe48cfp-1022,0x1.a2e8e77438bbbp+1022,-0x1.1ef2b6e38cd5cp+219,-0x1.6b6bedf777e79p+0,-0x1.f7bd92ac8640ap-563,-0x0.84b03b5e72febp-1022};
double o=77;
TEST("R286_l1",vmar_na_norm_l1(V(a,8),&o)==VMAR_NA_OK && (bits_equal(o,0x1.a2e8e77438bbbp+1022)));
}
{
double a[]={-0x1.9abdfe00a883bp+1023,-0x1.9abdfe00a883bp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R287_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.9abdfe00a883bp+1023,-0x1.9abdfe00a883bp+1023,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R287_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.9abdfe00a883bp+1023,-0x1.9abdfe00a883bp+1023,0x1p+0};
double o=77;
TEST("R287_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.9abdfe00a883bp+1023,-0x1.9abdfe00a883bp+1023,0x1p+0};
double o=77;
TEST("R287_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.074fc5522c7f5p-457,0x1.1b7da3b074092p-1021,0x1.cd157244fec6ep-1,-0x1.f7051768f395fp+0,-0x1.28f08c560fda5p+1022};
double b[]={0x1.2cd8cc2dfa6a6p+744,0x0.13d10b4995fc4p-1022,-0x0.312f11e717480p-1022,-0x1.32694284c10e5p+1023,-0x1.a29dcdc3617c4p+1022};
double o=77;
TEST("R288_dot",vmar_na_dot(V(a,5),V(b,5),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.074fc5522c7f5p-457,0x1.1b7da3b074092p-1021,0x1.cd157244fec6ep-1,-0x1.f7051768f395fp+0,-0x1.28f08c560fda5p+1022};
double b[]={0x1.2cd8cc2dfa6a6p+744,0x0.13d10b4995fc4p-1022,-0x0.312f11e717480p-1022,-0x1.32694284c10e5p+1023,-0x1.a29dcdc3617c4p+1022};
double o=77;
TEST("R288_distance",vmar_na_distance_l2(V(a,5),V(b,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.38647f3b1a236p+1023)));
}
{
double a[]={0x1.074fc5522c7f5p-457,0x1.1b7da3b074092p-1021,0x1.cd157244fec6ep-1,-0x1.f7051768f395fp+0,-0x1.28f08c560fda5p+1022};
double o=77;
TEST("R288_l2",vmar_na_norm_l2(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.28f08c560fda5p+1022)));
}
{
double a[]={0x1.074fc5522c7f5p-457,0x1.1b7da3b074092p-1021,0x1.cd157244fec6ep-1,-0x1.f7051768f395fp+0,-0x1.28f08c560fda5p+1022};
double o=77;
TEST("R288_l1",vmar_na_norm_l1(V(a,5),&o)==VMAR_NA_OK && (bits_equal(o,0x1.28f08c560fda5p+1022)));
}
{
double a[]={-0x1.d5fe47003bf34p+0};
double b[]={0x1.45efd70f78407p-733};
double o=77;
TEST("R289_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,-0x1.2b3211ae44d05p-732)));
}
{
double a[]={-0x1.d5fe47003bf34p+0};
double b[]={0x1.45efd70f78407p-733};
double o=77;
TEST("R289_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d5fe47003bf34p+0)));
}
{
double a[]={-0x1.d5fe47003bf34p+0};
double o=77;
TEST("R289_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d5fe47003bf34p+0)));
}
{
double a[]={-0x1.d5fe47003bf34p+0};
double o=77;
TEST("R289_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.d5fe47003bf34p+0)));
}
{
double a[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double b[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double o=77;
TEST("R290_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double b[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double o=77;
TEST("R290_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double o=77;
TEST("R290_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e9c4e20d3bd0ap+1023)));
}
{
double a[]={0x1.bbe3e7ea7d4fbp+1022,0x1.3be47843ee5a1p+1022,-0x1.10b789813a109p-805,-0x1.d54270436e8e0p-1021,0x1.7a03d56a51b3ep-1,-0x1.014668feaf06dp+1022,-0x1.8228f06f787e3p+1023};
double o=77;
TEST("R290_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.eb037fe4ea36bp-1};
double b[]={0x1.7c35d31373e44p-1022};
double o=77;
TEST("R291_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6ca037353c012p-1022)));
}
{
double a[]={0x1.eb037fe4ea36bp-1};
double b[]={0x1.7c35d31373e44p-1022};
double o=77;
TEST("R291_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eb037fe4ea36bp-1)));
}
{
double a[]={0x1.eb037fe4ea36bp-1};
double o=77;
TEST("R291_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eb037fe4ea36bp-1)));
}
{
double a[]={0x1.eb037fe4ea36bp-1};
double o=77;
TEST("R291_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.eb037fe4ea36bp-1)));
}
{
double a[]={0x1.04d9b84df2d46p+1023,-0x1.a2f0d402f84a1p+1023,-0x1.23f8f2eebb208p-1022,0x1.dd0922684b352p+412,-0x1.4b248f1c0ae20p+1022,-0x1.e848298f16877p-92,-0x1.5a27ac06268ebp-1022};
double b[]={0x1.eca5689a11003p+1023,0x1.6ed8231a0af8fp-1022,0x0.76a15529c0836p-1022,-0x1.527ac8b3c4941p+795,0x1.e0249b37d4a91p+1022,-0x1.3e6f4ed8a8fbbp-1022,0x1.e452bdb252478p+1022};
double o=77;
TEST("R292_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.04d9b84df2d46p+1023,-0x1.a2f0d402f84a1p+1023,-0x1.23f8f2eebb208p-1022,0x1.dd0922684b352p+412,-0x1.4b248f1c0ae20p+1022,-0x1.e848298f16877p-92,-0x1.5a27ac06268ebp-1022};
double b[]={0x1.eca5689a11003p+1023,0x1.6ed8231a0af8fp-1022,0x0.76a15529c0836p-1022,-0x1.527ac8b3c4941p+795,0x1.e0249b37d4a91p+1022,-0x1.3e6f4ed8a8fbbp-1022,0x1.e452bdb252478p+1022};
double o=77;
TEST("R292_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.04d9b84df2d46p+1023,-0x1.a2f0d402f84a1p+1023,-0x1.23f8f2eebb208p-1022,0x1.dd0922684b352p+412,-0x1.4b248f1c0ae20p+1022,-0x1.e848298f16877p-92,-0x1.5a27ac06268ebp-1022};
double o=77;
TEST("R292_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.04d9b84df2d46p+1023,-0x1.a2f0d402f84a1p+1023,-0x1.23f8f2eebb208p-1022,0x1.dd0922684b352p+412,-0x1.4b248f1c0ae20p+1022,-0x1.e848298f16877p-92,-0x1.5a27ac06268ebp-1022};
double o=77;
TEST("R292_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.058f95bc29a33p-1022};
double b[]={0x1.ee55a12424540p-1022};
double o=77;
TEST("R293_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={0x1.058f95bc29a33p-1022};
double b[]={0x1.ee55a12424540p-1022};
double o=77;
TEST("R293_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.e8c60b67fab0dp-1022)));
}
{
double a[]={0x1.058f95bc29a33p-1022};
double o=77;
TEST("R293_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.058f95bc29a33p-1022)));
}
{
double a[]={0x1.058f95bc29a33p-1022};
double o=77;
TEST("R293_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.058f95bc29a33p-1022)));
}
{
double a[]={-0x1.bddb8da655c3ep-1021,-0x1.bddb8da655c3ep-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R294_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.bddb8da655c3ep-1021,-0x1.bddb8da655c3ep-1021,0x1p+0};
double b[]={0x1p+0,-0x1p+0,0x1p+0};
double o=77;
TEST("R294_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.6a09e667f3bcdp+0)));
}
{
double a[]={-0x1.bddb8da655c3ep-1021,-0x1.bddb8da655c3ep-1021,0x1p+0};
double o=77;
TEST("R294_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.bddb8da655c3ep-1021,-0x1.bddb8da655c3ep-1021,0x1p+0};
double o=77;
TEST("R294_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.0000000000000p+0)));
}
{
double a[]={-0x1.ceac21d3f6da6p+1022};
double b[]={-0x1.ceac21d3f6da6p+1022};
double o=77;
TEST("R295_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.ceac21d3f6da6p+1022};
double b[]={-0x1.ceac21d3f6da6p+1022};
double o=77;
TEST("R295_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x0.0p+0)));
}
{
double a[]={-0x1.ceac21d3f6da6p+1022};
double o=77;
TEST("R295_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ceac21d3f6da6p+1022)));
}
{
double a[]={-0x1.ceac21d3f6da6p+1022};
double o=77;
TEST("R295_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.ceac21d3f6da6p+1022)));
}
{
double a[]={0x1.2faaa0333e8a3p+1023,0x1.b6b340aac1966p-1021,0x1.c8ec9039177d5p+1022,0x1.d878487943c65p+577};
double b[]={-0x1.ed271848fd6fcp+1022,0x1.150f73c7d3e1fp+1022,0x1.27cb8fc09e14cp-910,0x1.ecbd757cbdc1bp-1022};
double o=77;
TEST("R296_dot",vmar_na_dot(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2faaa0333e8a3p+1023,0x1.b6b340aac1966p-1021,0x1.c8ec9039177d5p+1022,0x1.d878487943c65p+577};
double b[]={-0x1.ed271848fd6fcp+1022,0x1.150f73c7d3e1fp+1022,0x1.27cb8fc09e14cp-910,0x1.ecbd757cbdc1bp-1022};
double o=77;
TEST("R296_distance",vmar_na_distance_l2(V(a,4),V(b,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.2faaa0333e8a3p+1023,0x1.b6b340aac1966p-1021,0x1.c8ec9039177d5p+1022,0x1.d878487943c65p+577};
double o=77;
TEST("R296_l2",vmar_na_norm_l2(V(a,4),&o)==VMAR_NA_OK && (bits_equal(o,0x1.7c02c76a7d9bap+1023)));
}
{
double a[]={0x1.2faaa0333e8a3p+1023,0x1.b6b340aac1966p-1021,0x1.c8ec9039177d5p+1022,0x1.d878487943c65p+577};
double o=77;
TEST("R296_l1",vmar_na_norm_l1(V(a,4),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12bfe298e5fb7p-1,0x1.0d11173b8a3ffp-1022,-0x1.9f2751cb4a0f4p+1023,-0x1.c099d9b32a571p+632,0x0.155c2e4c0fa41p-1022,-0x1.e8e0da3f471c3p-1,0x1.ceb87b3d4ab22p+1023};
double b[]={0x1.1b152dda03cadp+333,-0x1.a0a337b3f668bp-1,0x1.cad17da5b94b7p+1022,-0x1.2e99988162f0fp-1021,-0x1.2a7bf0dd87f22p+1023,-0x1.4971165653b7dp-801,0x1.5dcb8c3d9ca46p-1};
double o=77;
TEST("R297_dot",vmar_na_dot(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12bfe298e5fb7p-1,0x1.0d11173b8a3ffp-1022,-0x1.9f2751cb4a0f4p+1023,-0x1.c099d9b32a571p+632,0x0.155c2e4c0fa41p-1022,-0x1.e8e0da3f471c3p-1,0x1.ceb87b3d4ab22p+1023};
double b[]={0x1.1b152dda03cadp+333,-0x1.a0a337b3f668bp-1,0x1.cad17da5b94b7p+1022,-0x1.2e99988162f0fp-1021,-0x1.2a7bf0dd87f22p+1023,-0x1.4971165653b7dp-801,0x1.5dcb8c3d9ca46p-1};
double o=77;
TEST("R297_distance",vmar_na_distance_l2(V(a,7),V(b,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12bfe298e5fb7p-1,0x1.0d11173b8a3ffp-1022,-0x1.9f2751cb4a0f4p+1023,-0x1.c099d9b32a571p+632,0x0.155c2e4c0fa41p-1022,-0x1.e8e0da3f471c3p-1,0x1.ceb87b3d4ab22p+1023};
double o=77;
TEST("R297_l2",vmar_na_norm_l2(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={-0x1.12bfe298e5fb7p-1,0x1.0d11173b8a3ffp-1022,-0x1.9f2751cb4a0f4p+1023,-0x1.c099d9b32a571p+632,0x0.155c2e4c0fa41p-1022,-0x1.e8e0da3f471c3p-1,0x1.ceb87b3d4ab22p+1023};
double o=77;
TEST("R297_l1",vmar_na_norm_l1(V(a,7),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.b3c13af5885e3p+133,0x1.691d478821e0dp-1,0x0.b185ff2b90e12p-1022};
double b[]={0x1.e3d825d84924dp+1022,-0x1.9a108d8ee8c7cp-1022,-0x0.9096c701ac78fp-1022};
double o=77;
TEST("R298_dot",vmar_na_dot(V(a,3),V(b,3),&o)==VMAR_NA_ERR_RANGE && (o==77));
}
{
double a[]={0x1.b3c13af5885e3p+133,0x1.691d478821e0dp-1,0x0.b185ff2b90e12p-1022};
double b[]={0x1.e3d825d84924dp+1022,-0x1.9a108d8ee8c7cp-1022,-0x0.9096c701ac78fp-1022};
double o=77;
TEST("R298_distance",vmar_na_distance_l2(V(a,3),V(b,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.e3d825d84924dp+1022)));
}
{
double a[]={0x1.b3c13af5885e3p+133,0x1.691d478821e0dp-1,0x0.b185ff2b90e12p-1022};
double o=77;
TEST("R298_l2",vmar_na_norm_l2(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b3c13af5885e3p+133)));
}
{
double a[]={0x1.b3c13af5885e3p+133,0x1.691d478821e0dp-1,0x0.b185ff2b90e12p-1022};
double o=77;
TEST("R298_l1",vmar_na_norm_l1(V(a,3),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b3c13af5885e3p+133)));
}
{
double a[]={-0x1.75ecb016f7119p-1};
double b[]={-0x1.286f5ef47c425p+1022};
double o=77;
TEST("R299_dot",vmar_na_dot(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.b0fc57eceb613p+1021)));
}
{
double a[]={-0x1.75ecb016f7119p-1};
double b[]={-0x1.286f5ef47c425p+1022};
double o=77;
TEST("R299_distance",vmar_na_distance_l2(V(a,1),V(b,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.286f5ef47c425p+1022)));
}
{
double a[]={-0x1.75ecb016f7119p-1};
double o=77;
TEST("R299_l2",vmar_na_norm_l2(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.75ecb016f7119p-1)));
}
{
double a[]={-0x1.75ecb016f7119p-1};
double o=77;
TEST("R299_l1",vmar_na_norm_l1(V(a,1),&o)==VMAR_NA_OK && (bits_equal(o,0x1.75ecb016f7119p-1)));
}
return finish();
}
