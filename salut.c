/* Salut ver 1.0.1 copyright 2005 Daniel Uppström, upda@eta.chalmers.se */
/* */
/* Most calculations from G. Gonzalez "Microwave Transistor Amplifiers", Prentice-Hall */



/*
    This file, salut.c, is part of Salut.

    Salut is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    Salut is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with Salut; if not, write to the Free Software
    Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
*/

#define VERSION "1.0.1"

#define HELPTEXT1 "\n****************************\n   Salut version "
#define HELPTEXT2  "\n\nS parameter manipulation program.\nCheck the README file for help. If installed properly it should be found under \"/usr/local/share/doc/salut/\".\n\n"


#include <math.h>
#include <complex.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

float Z=50e0;

complex *s11, *s21, *s12, *s22;
//complex *gamma;
complex *y11, *y21, *y12, *y22;
complex *Y11, *Y21, *Y12, *Y22;
complex *z11, *z21, *z12, *z22;
complex *Z11, *Z21, *Z12, *Z22;

float *freq;
float s11mag, s11ang, s12mag, s12ang, s21mag, s21ang, s22mag, s22ang;

float cL=1e-19, cRL=1e9, cC=1e-19, cR=1e9;
float p1termL=1e-19, p1termRL=1e9, p1termC=1e-19, p1termR=1e9;
float p2termL=1e-19, p2termRL=1e9, p2termC=1e-19, p2termR=1e9;
float p1termcC=0;
float p1parC=0, p1parL=1e9, p1parRL=1e9, p1parR=1e9;
float p2parC=0, p2parL=1e9, p2parRL=1e9, p2parR=1e9;

int common=0, p1term=0, p2term=0, p1par=0, p2par=0, stab=0;

float cTsZ=0, cToZ=0;
float cTl=0, cTf=0;
float p1termTsZ=0, p1termToZ=0;
float p1termTl=0, p1termTf=0;
float p2termTsZ=0, p2termToZ=0;
float p2termTl=0, p2termTf=0;

float fmult;

int freqs=1;
int n;
int testchar;
int do_conv=0;

char trash[300]; 
char *infilename;
char *outfilename;
char *s, unit[10];
FILE *infile, *outfile; 

size_t buf_size;
ssize_t ss;

int s2z(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int z2s(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int s2y(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int y2s(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int ce2cb(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int ce2cc(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int cb2ce(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int cb2cc(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int cc2ce(complex,complex,complex,complex,complex*,complex*,complex*,complex*);
int cc2cb(complex,complex,complex,complex,complex*,complex*,complex*,complex*);

int main(int argc, char* argv[]) {
  
  int next_option;
  const char* const short_options = "ho:Z:s";
  const struct option long_options[] = {
    { "help", 0, 0, 'h' },
    { "cL", 1, 0, 800 },
    { "cRL", 1, 0, 801 },
    { "cC", 1, 0, 802 },
    { "cR", 1, 0, 803 },
    { "cTs", 1, 0, 804 },
    { "cTo", 1, 0, 805 },
    { "cTl", 1, 0, 806 },
    { "cTf", 1, 0, 807 },
    { "p1termL", 1, 0, 810 },
    { "p1termRL", 1, 0, 811 },
    { "p1termC", 1, 0, 812 },
    { "p1termR", 1, 0, 813 },
    { "p1termTs", 1, 0, 814 },
    { "p1termTo", 1, 0, 815 },
    { "p1termTl", 1, 0, 816 },
    { "p1termTf", 1, 0, 817 },
    { "p2termL", 1, 0, 820 },
    { "p2termRL", 1, 0, 821 },
    { "p2termC", 1, 0, 822 },
    { "p2termR", 1, 0, 823 },
    { "p2termTs", 1, 0, 824 },
    { "p2termTo", 1, 0, 825 },
    { "p2termTl", 1, 0, 826 },
    { "p2termTf", 1, 0, 827 },
    { "p1parC", 1, 0, 840 },
    { "p1parL", 1, 0, 841 },
    { "p1parRL", 1, 0, 842 },
    { "p1parR", 1, 0, 843 },
    { "p2parC", 1, 0, 844 },
    { "p2parL", 1, 0, 845 },
    { "p2parRL", 1, 0, 846 },
    { "p2parR", 1, 0, 847 },
    { "ce2cb", 0, 0, 1000 },
    { "ce2cc", 0, 0, 1001 },
    { "cb2ce", 0, 0, 1002 },
    { "cb2cc", 0, 0, 1003 },
    { "cc2ce", 0, 0, 1004 },
    { "cc2cb", 0, 0, 1005 },
    { 0, 0, 0, 0 }
  };

  do {
    next_option = getopt_long (argc, argv, short_options, long_options, 0);
    
    switch(next_option) {
    case 'h':
      fprintf(stdout, "%s%s%s", HELPTEXT1, VERSION, HELPTEXT2);
      exit(0);
      break;
    case 800:
      sscanf(optarg,"%f",&cL);
      if(cRL==1e9)
	cRL=0;
      common=1;
      break;
    case 801:
      sscanf(optarg,"%f",&cRL);
      common=1;
      break;
    case 802:
      sscanf(optarg,"%f",&cC);
      common=1;
      break;
    case 803:
      sscanf(optarg,"%f",&cR);
      common=1;
      break;
    case 804:
      sscanf(optarg,"%f",&cTsZ);
      common=1;
      break;
    case 805:
      sscanf(optarg,"%f",&cToZ);
      common=1;
      break;
    case 806:
      sscanf(optarg,"%f",&cTl);
      common=1;
      break;
    case 807:
      sscanf(optarg,"%f",&cTf);
      common=1;
      break;
    case 810:
      sscanf(optarg,"%f",&p1termL);
      if(p1termRL==1e9)
	p1termRL=0;
      p1term=1;
      break;
    case 811:
      sscanf(optarg,"%f",&p1termRL);
      p1term=1;
      break;
    case 812:
      sscanf(optarg,"%f",&p1termC);
      p1term=1;
      break;
    case 813:
      sscanf(optarg,"%f",&p1termR);
      p1term=1;
      break;
    case 814:
      sscanf(optarg,"%f",&p1termTsZ);
      p1term=1;
      break;
    case 815:
      sscanf(optarg,"%f",&p1termToZ);
      p1term=1;
      break;
    case 816:
      sscanf(optarg,"%f",&p1termTl);
      p1term=1;
      break;
    case 817:
      sscanf(optarg,"%f",&p1termTf);
      p1term=1;
      break;
    case 820:
      sscanf(optarg,"%f",&p2termL);
      if(p2termRL==1e9)
	p2termRL=0;
      p2term=1;
      break;
    case 821:
      sscanf(optarg,"%f",&p2termRL);
      p2term=1;
      break;
    case 822:
      sscanf(optarg,"%f",&p2termC);
      p2term=1;
      break;
    case 823:
      sscanf(optarg,"%f",&p2termR);
      p2term=1;
      break;
    case 824:
      sscanf(optarg,"%f",&p2termTsZ);
      p2term=1;
      break;
    case 825:
      sscanf(optarg,"%f",&p2termToZ);
      p2term=1;
      break;
    case 826:
      sscanf(optarg,"%f",&p2termTl);
      p2term=1;
      break;
    case 827:
      sscanf(optarg,"%f",&p2termTf);
      p2term=1;
      break;
    case 840:
      sscanf(optarg,"%f",&p1parC);
      p1par=1;
      break;
    case 841:
      sscanf(optarg,"%f",&p1parL);
      p1par=1;
      if(p1parRL==1e9)
	p1parRL=0;
      break;
    case 842:
      sscanf(optarg,"%f",&p1parRL);
      p1par=1;
      break;
    case 843:
      sscanf(optarg,"%f",&p1parR);
      p1par=1;
      break;
    case 844:
      sscanf(optarg,"%f",&p2parC);
      p2par=1;
      break;
    case 845:
      sscanf(optarg,"%f",&p2parL);
      p2par=1;
      if(p2parRL==1e9)
	p2parRL=0;
      break;
    case 846:
      sscanf(optarg,"%f",&p2parRL);
      p2par=1;
      break;
    case 847:
      sscanf(optarg,"%f",&p2parR);
      p2par=1;
      break;
    case 'Z':
      sscanf(optarg,"%f",&Z);
      break;
    case 'o':
      outfilename = optarg;
    break;
    case 's':
      stab=1;
    break;
    default:
      if(next_option >= 1000 && do_conv >= 1000) {
	fprintf(stderr,"?? Multiple conversion arguments. aborting\n");
	exit(-1);
      }
      else if(next_option >= 1000)
	do_conv=next_option;
    }
  } while (next_option != -1);

  infilename = argv[optind];

  // read s matrix

  infile = fopen(infilename,"r");
  if(!infile) {
    fprintf(stderr,"No valid s2p file specified. aborting\n");
    exit(-1);
  }

  if(p1term && p2term) {
    fprintf(stderr,"Cannot terminate both p1 and p2. aborting\n");
    exit(-1);
  }

  if((cTsZ && cToZ) || (p1termTsZ && p1termToZ) || (p2termTsZ && p2termToZ) ) {
    fprintf(stderr,"Transmission line cannot be both open and short-circuited. aborting\n");
    exit(-1);
  }

  if( ((cTsZ || cToZ) && (!cTl || !cTf)) || ((p1termTsZ || p1termToZ) && (!p1termTl || !p1termTf)) || ((p2termTsZ || p2termToZ) && (!p2termTl || !p2termTf)) ) {
    fprintf(stderr,"Transmission line must be specified by three parameters. aborting\n");
    exit(-1);
  }

  if((p1term && do_conv) || (p2term && do_conv) || (common && do_conv)
     || (p1par && do_conv) || (p2par && do_conv)) {
    fprintf(stderr,"In order to avoid confusion, do common junction conversion as a single operation step. E.g.\n%s device.s2p --ce2cb > device_cb.s2p\n%s device_cb.s2p [ ... ] > device_cb_somecircuit.s2p\n\naborting.\n", argv[0], argv[0]);
    exit(-1);
  }

  freqs=0;

  buf_size=300;

  do {
    testchar = fgetc(infile);
    if((char)testchar=='!') {
      if(freqs)
	ss=-1; // skip noise data etc
      else
	ss=getline(&trash,&buf_size,infile); 
    }
    else if((char)testchar=='#') {
      if(freqs)
	ss=-1; // skip noise data etc
      else {
	fscanf(infile,"%s",unit);
	if(!strcmp(unit,"Hz")|!strcmp(unit,"HZ"))
	  fmult=1;
	else if(!strcmp(unit,"kHz")|!strcmp(unit,"KHZ"))
	  fmult=1e3;
	else if(!strcmp(unit,"MHz")|!strcmp(unit,"MHZ"))
	  fmult=1e6;
	else if(!strcmp(unit,"GHz")|!strcmp(unit,"GHZ"))
	  fmult=1e9;
	else {
	  fprintf(stderr,"Cannot find frequency unit in parameter file. aborting\n");
	  exit(-1);
	}
	ss=getline(&trash,&buf_size,infile);
      }
    }
    else if((char)testchar=='\n') {
    }
    else {
      ss=getline(&trash,&buf_size,infile);
      if((ss>16)) 
	freqs++;
    }
  } while(ss!=-1);

  if(freqs==0) {
    fprintf(stderr,"Cannot find data in file. aborting.\n");
    exit(-1);
  }

  freq=(float*)malloc(sizeof(float)*freqs);

  s11=(complex*)malloc(sizeof(complex)*freqs);
  s12=(complex*)malloc(sizeof(complex)*freqs);
  s21=(complex*)malloc(sizeof(complex)*freqs);
  s22=(complex*)malloc(sizeof(complex)*freqs);

  rewind(infile);

  n=0;

  do {
    testchar = fgetc(infile);
    if((char)testchar=='!' || (char)testchar=='#')
      ss=getline(&trash,&buf_size,infile); 
    else if((char)testchar=='\n') {
    }
    else {
      ungetc(testchar,infile); // rewind
      fscanf(infile,"%f %f %f %f %f %f %f %f %f", &freq[n], &s11mag, &s11ang, 
	     &s21mag, &s21ang, &s12mag, &s12ang, &s22mag, &s22ang);
      float fact=M_PI/180;
      s11[n]=s11mag*cos(s11ang*fact)+I*s11mag*sin(s11ang*fact);
      s12[n]=s12mag*cos(s12ang*fact)+I*s12mag*sin(s12ang*fact);
      s21[n]=s21mag*cos(s21ang*fact)+I*s21mag*sin(s21ang*fact);
      s22[n]=s22mag*cos(s22ang*fact)+I*s22mag*sin(s22ang*fact);
      ss=getline(&trash,&buf_size,infile); 
      if(s11mag+s12mag+s21mag+s22mag>1e-5)
	n++;
    }
  } while(n<freqs);


  if(do_conv) {  // convert between common junction?

    y11=(complex*)malloc(sizeof(complex)*freqs);
    y12=(complex*)malloc(sizeof(complex)*freqs);
    y21=(complex*)malloc(sizeof(complex)*freqs);
    y22=(complex*)malloc(sizeof(complex)*freqs);

    Y11=(complex*)malloc(sizeof(complex)*freqs);
    Y12=(complex*)malloc(sizeof(complex)*freqs);
    Y21=(complex*)malloc(sizeof(complex)*freqs);
    Y22=(complex*)malloc(sizeof(complex)*freqs);

    for(n=0; n<freqs; n++) {
      s2y(s11[n], s12[n], s21[n], s22[n], &y11[n], &y12[n], &y21[n], &y22[n]);
    }

    if(do_conv == 1000) { // ce2cb
      for(n=0; n<freqs; n++)
	yce2ycb(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
    else if(do_conv == 1001) { // ce2cc
      for(n=0; n<freqs; n++)
	yce2ycc(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
    else if(do_conv == 1002) { // cb2ce
      for(n=0; n<freqs; n++)
	ycb2yce(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
    else if(do_conv == 1003) { // cb2cc
      for(n=0; n<freqs; n++)
	ycb2ycc(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
    else if(do_conv == 1004) { // cc2ce
      for(n=0; n<freqs; n++)
	ycc2yce(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
    else if(do_conv == 1005) { // cc2cb
      for(n=0; n<freqs; n++)
	ycc2ycb(y11[n], y12[n], y21[n], y22[n], &Y11[n], &Y12[n], &Y21[n], &Y22[n]);
    }
  
    for(n=0; n<freqs; n++)
      y2s(Y11[n], Y12[n], Y21[n], Y22[n], &s11[n], &s12[n], &s21[n], &s22[n]);
  }
  

  if(p1par || p2par) {

    // convert to y matrix
  
    y11=(complex*)malloc(sizeof(complex)*freqs);
    y12=(complex*)malloc(sizeof(complex)*freqs);
    y21=(complex*)malloc(sizeof(complex)*freqs);
    y22=(complex*)malloc(sizeof(complex)*freqs);

    for(n=0; n<freqs; n++) {
      s2y(s11[n], s12[n], s21[n], s22[n], &y11[n], &y12[n], &y21[n], &y22[n]);
    }

    for(n=0; n<freqs; n++) {
      y11[n]+=1/p1parR+I*2*M_PI*freq[n]*fmult*p1parC
	      +1/(p1parRL+I*2*M_PI*freq[n]*fmult*p1parL);
      y22[n]+=1/p2parR+I*2*M_PI*freq[n]*fmult*p2parC
              +1/(p2parRL+I*2*M_PI*freq[n]*fmult*p2parL);
    }

    for(n=0; n<freqs; n++) {
      y2s(y11[n], y12[n], y21[n], y22[n], &s11[n], &s12[n], &s21[n], &s22[n]);
    }


  }  

  if(common) { // if components in common junction

    // convert to z matrix
  

    z11=(complex*)malloc(sizeof(complex)*freqs);
    z12=(complex*)malloc(sizeof(complex)*freqs);
    z21=(complex*)malloc(sizeof(complex)*freqs);
    z22=(complex*)malloc(sizeof(complex)*freqs);

    for(n=0; n<freqs; n++) {
      s2z(s11[n], s12[n], s21[n], s22[n], &z11[n], &z12[n], &z21[n], &z22[n]);
    }

    // calculate series z matrix

    Z11=(complex*)malloc(sizeof(complex)*freqs);
    Z12=(complex*)malloc(sizeof(complex)*freqs);
    Z21=(complex*)malloc(sizeof(complex)*freqs);
    Z22=(complex*)malloc(sizeof(complex)*freqs);

    for(n=0; n<freqs; n++) {
      complex v = 1/(1/(cRL+I*2*M_PI*freq[n]*fmult*cL)+I*2*M_PI*freq[n]*fmult*cC+1/cR);
      if(cTsZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/cTf*cTl/360; // minus since we move from load
	complex Zline = cTsZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	v=1/(1/v+1/Zline);
      }
      else if(cToZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/cTf*cTl/360; // minus since we move from load
	complex Zline = cToZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	v=1/(1/v+1/Zline);
      }
      Z11[n]=v;
      Z12[n]=v;
      Z21[n]=v;
      Z22[n]=v;
    }


    // add z matrices

    for(n=0; n<freqs; n++) {
      z11[n] = z11[n] + Z11[n];
      z12[n] = z12[n] + Z12[n];
      z21[n] = z21[n] + Z21[n];
      z22[n] = z22[n] + Z22[n];
    }

    // convert to total s matrix

    for(n=0; n<freqs; n++) {
      z2s(z11[n], z12[n], z21[n], z22[n], &s11[n], &s12[n], &s21[n], &s22[n]);
    }
  }

  if(p1term) {
    //gamma=(complex*)malloc(sizeof(complex)*freqs);

    for(n=0; n<freqs; n++) {
      complex ZL=1/(1/(p1termRL+I*2*M_PI*freq[n]*fmult*p1termL)+I*2*M_PI*freq[n]*fmult*p1termC+1/p1termR);
      if(p1termTsZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/p1termTf*p1termTl/360; // minus since we move from load
	complex Zline = p1termTsZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	ZL=1/(1/ZL+1/Zline);
      }
      else if(p1termToZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/p1termTf*p1termTl/360; // minus since we move from load
	complex Zline = p1termToZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	ZL=1/(1/ZL+1/Zline);
      }
      complex gamma=(ZL-Z)/(ZL+Z);
      s22[n]+=s12[n]*s21[n]*gamma/(1-s11[n]*gamma);
    }
  }
  else if(p2term) {
    
    for(n=0; n<freqs; n++) {
      complex ZL=1/(1/(p2termRL+I*2*M_PI*freq[n]*fmult*p2termL)+I*2*M_PI*freq[n]*fmult*p2termC+1/p2termR);
      if(p2termTsZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/p2termTf*p2termTl/360; // minus since we move from load
	complex Zline = p2termTsZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	ZL=1/(1/ZL+1/Zline);
      }
      else if(p2termToZ) {
	complex TG = -1;
	complex phi= -2*M_PI*I*(freq[n]*fmult)/p2termTf*p2termTl/360; // minus since we move from load
	complex Zline = p2termTsZ*(cexp(-phi)+TG*cexp(phi))/(cexp(-phi)-TG*cexp(phi));
	ZL=1/(1/ZL+1/Zline);
      }
      complex gamma=(ZL-Z)/(ZL+Z);
      s11[n]+=s12[n]*s21[n]*gamma/(1-s22[n]*gamma);
    }
  }

  // write new s-parameters

  if(outfilename) {
    outfile=fopen(outfilename,"w");
  }
  else
    outfile=stdout;

  if(!p1term &! p2term) { // two-port
    fprintf(outfile,"! Based on \"%s\".\n",infilename);
    if(do_conv==1000)
      fprintf(outfile,"! Converted from common emitter/source to common base/gate.\n");
    else if(do_conv==1001)
      fprintf(outfile,"! Converted from common emitter/source to common collector/drain.\n");
    else if(do_conv==1002)
      fprintf(outfile,"! Converted from common base/gate to common emitter/source.\n");
    else if(do_conv==1003)
      fprintf(outfile,"! Converted from common base/gate to common collector/drain.\n");
    else if(do_conv==1004)
      fprintf(outfile,"! Converted from common collector/drain to common emitter/source.\n");
    else if(do_conv==1005)
      fprintf(outfile,"! Converted from common collector/drain to common base/gate.\n");
    fprintf(outfile,"! File generated by Salut ver %s\n", VERSION );
    fprintf(outfile,"!\n");
    fprintf(outfile,"# %s S MA R %.0f\n", unit, Z);
    fprintf(outfile,"! Freq           S11              S21            S12             S22       ! GUM [dB]   ");
    if(stab)
      fprintf(outfile,"K     Delta");
    fprintf(outfile,"\n");
    for(n=0;n<freqs;n++) {
      float fact=180/M_PI; 
      if(cabs(s11[n])<1 && cabs(s22[n])<1)
	fprintf(outfile,"%9.3f   %5.3f  %6.1f   %6.3f  %6.1f   %5.3f  %6.1f   %5.3f  %6.1f !  %5.1f    ",freq[n],
		cabs(s11[n]), carg(s11[n])*fact, 
		cabs(s21[n]), carg(s21[n])*fact, 
		cabs(s12[n]), carg(s12[n])*fact, 
		cabs(s22[n]), carg(s22[n])*fact,
		20*log(cabs(s21[n]))/log(10));
      else
	fprintf(outfile,"%9.3f   %5.3f  %6.1f   %6.3f  %6.1f   %5.3f  %6.1f   %5.3f  %6.1f !     -     ",freq[n],
		cabs(s11[n]), carg(s11[n])*fact, 
		cabs(s21[n]), carg(s21[n])*fact, 
		cabs(s12[n]), carg(s12[n])*fact, 
		cabs(s22[n]), carg(s22[n])*fact);
      if(stab) {
	float D=cabs(s11[n]*s22[n]-s12[n]*s21[n]);
	float K=(1-pow(cabs(s11[n]),2)-pow(cabs(s22[n]),2)+pow(D,2))/(2*cabs(s12[n]*s21[n]));
	fprintf(outfile,"%5.2f  %3.2f",K,D);
      }
      fprintf(outfile,"\n");

    }
    fprintf (outfile,"\n");
  }
  else if(p1term) { // s22 => s11 one-port
    fprintf(outfile,"! Based on \"%s\".\n",infilename);
    if(do_conv==1000)
      fprintf(outfile,"! Converted from common emitter/source to common base/gate.\n");
    else if(do_conv==1001)
      fprintf(outfile,"! Converted from common emitter/source to common collector/drain.\n");
    else if(do_conv==1002)
      fprintf(outfile,"! Converted from common base/gate to common emitter/source.\n");
    else if(do_conv==1003)
      fprintf(outfile,"! Converted from common base/gate to common collector/drain.\n");
    else if(do_conv==1004)
      fprintf(outfile,"! Converted from common collector/drain to common emitter/source.\n");
    else if(do_conv==1005)
      fprintf(outfile,"! Converted from common collector/drain to common base/gate.\n");
    fprintf(outfile,"! File generated by Salut ver %s\n", VERSION);
    fprintf(outfile,"!\n");
    fprintf(outfile,"# %s S MA R %.0f\n", unit, Z);
    fprintf(outfile,"! Freq           S11     !       eqv Z\n");
    for(n=0;n<freqs;n++) {
      float fact=180/M_PI; 
      fprintf(outfile,"%9.3f  %5.3f  %6.1f !  %6.1f %6.1fj \n",freq[n],
	      cabs(s22[n]), carg(s22[n])*fact, 
	      creal(Z*(1+s22[n])/(1-s22[n])), cimag(Z*(1+s22[n])/(1-s22[n])));  // kolla igen!
    }
    fprintf (outfile,"\n");
  }
  else if(p2term) { // one-port
    fprintf(outfile,"! Based on \"%s\".\n",infilename);
    if(do_conv==1000)
      fprintf(outfile,"! Converted from common emitter/source to common base/gate.\n");
    else if(do_conv==1001)
      fprintf(outfile,"! Converted from common emitter/source to common collector/drain.\n");
    else if(do_conv==1002)
      fprintf(outfile,"! Converted from common base/gate to common emitter/source.\n");
    else if(do_conv==1003)
      fprintf(outfile,"! Converted from common base/gate to common collector/drain.\n");
    else if(do_conv==1004)
      fprintf(outfile,"! Converted from common collector/drain to common emitter/source.\n");
    else if(do_conv==1005)
      fprintf(outfile,"! Converted from common collector/drain to common base/gate.\n");
    fprintf(outfile,"! File generated by Salut ver %s\n", VERSION);
    fprintf(outfile,"!\n");
    fprintf(outfile,"# %s S MA R %.0f\n", unit, Z);
    fprintf(outfile,"! Freq           S11     !       equ Z\n");
    for(n=0;n<freqs;n++) {
      float fact=180/M_PI; 
      fprintf(outfile,"%9.3f  %5.3f  %6.1f !  %6.1f %6.1fj \n",freq[n],
	      cabs(s11[n]), carg(s11[n])*fact, 
	      creal(Z*(1+s11[n])/(1-s11[n])), cimag(Z*(1+s11[n])/(1-s11[n])));  // kolla igen!
    }
    fprintf (outfile,"\n");
  }

}

int s2z(complex s11, complex s12, complex s21, complex s22,
	complex *z11, complex *z12, complex *z21, complex *z22) {

  complex d5 = (1-s11)*(1-s22)-s12*s21;
  
  *z11 = Z*((1+s11)*(1-s22)+s12*s21)/d5;
  *z12 = Z*2*s12/d5;
  *z21 = Z*2*s21/d5;
  *z22 = Z*((1-s11)*(1+s22)+s12*s21)/d5;

} 

int z2s(complex z11, complex z12, complex z21, complex z22,
	complex *s11, complex *s12, complex *s21, complex *s22) {

  z11 = z11/Z;
  z12 = z12/Z;
  z21 = z21/Z;
  z22 = z22/Z;

  complex d1 = (z11+1)*(z22+1)-z12*z21;
  
  *s11 = ((z11-1)*(z22+1)-z12*z21)/d1;
  *s12 = 2*z12/d1;
  *s21 = 2*z21/d1;
  *s22 = ((z11+1)*(z22-1)-z12*z21)/d1;

} 

int s2y(complex s11, complex s12, complex s21, complex s22,
	complex *y11, complex *y12, complex *y21, complex *y22) {

  complex d6 = (1+s11)*(1+s22)-s12*s21;

  *y11 = ((1-s11)*(1+s22)+s12*s21)/d6;
  *y12 = -2*s12/d6;
  *y21 = -2*s21/d6;
  *y22 = ((1+s11)*(1-s22)+s12*s21)/d6;

  *y11=*y11/Z;
  *y12=*y12/Z;
  *y21=*y21/Z;
  *y22=*y22/Z;

} 

int y2s(complex y11, complex y12, complex y21, complex y22,
	complex *s11, complex *s12, complex *s21, complex *s22) {

  y11 = y11*Z;
  y12 = y12*Z;
  y21 = y21*Z;
  y22 = y22*Z;

  complex d2 = (1+y11)*(1+y22)-y12*y21;
  
  *s11 = ((1-y11)*(1+y22)+y12*y21)/d2;
  *s12 = -2*y12/d2;
  *s21 = -2*y21/d2;
  *s22 = ((1+y11)*(1-y22)+y12*y21)/d2;

} 

int yce2ycb(complex y11e, complex y12e, complex y21e, complex y22e,
	complex *y11b, complex *y12b, complex *y21b, complex *y22b) {

  *y11b = y11e + y12e + y21e + y22e;
  *y12b = - y12e - y22e;
  *y21b = - y21e - y22e;
  *y22b = y22e;
}


int yce2ycc(complex y11e, complex y12e, complex y21e, complex y22e,
	complex *y11c, complex *y12c, complex *y21c, complex *y22c) {

  *y11c = y11e;
  *y12c = - y11e - y12e;
  *y21c = - y11e - y21e;
  *y22c = y11e + y12e + y21e + y22e;
}

int ycb2yce(complex y11b, complex y12b, complex y21b, complex y22b,
	complex *y11e, complex *y12e, complex *y21e, complex *y22e) {

  *y11e = y11b + y12b + y21b + y22b;
  *y12e = - y12b - y22b;
  *y21e = - y21b - y22b;
  *y22e = y22b;
}


int ycb2ycc(complex y11b, complex y12b, complex y21b, complex y22b,
	complex *y11c, complex *y12c, complex *y21c, complex *y22c) {

  *y11c = y11b + y12b + y21b + y22b;
  *y12c = - y11b - y21b;
  *y21c = - y11b - y12b;
  *y22c = y11b;
}

int ycc2yce(complex y11c, complex y12c, complex y21c, complex y22c,
	complex *y11e, complex *y12e, complex *y21e, complex *y22e) {

  *y11e = y11c;
  *y12e = - y11c - y12c;
  *y21e = - y11c - y21c;
  *y22e = y11c + y12c + y21c + y22c;
}


int ycc2ycb(complex y11c, complex y12c, complex y21c, complex y22c,
	complex *y11b, complex *y12b, complex *y21b, complex *y22b) {

  *y11b = y22c;
  *y12b = - y21c - y22c;
  *y21b = - y12c - y22c;
  *y22b = y11c + y12c + y21c + y22c;
}
