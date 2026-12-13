/* 
 * PolycarpEdgeProximity - Determining if a point is near a line segment or if two line segments are near each other
 *
 * Contact: Anthony Narkawicz (anthony.narkawicz@nasa.gov), George Hagen (george.hagen@nasa.gov)
 * 
 * Copyright (c) 2015-2017 United States Government as represented by
 * the National Aeronautics and Space Administration.  No copyright
 * is claimed in the United States under Title 17, U.S.Code. All Other
 * Rights Reserved.
 */
package gov.nasa.larcfm.ACCoRD;

import gov.nasa.larcfm.Util.Util;
import gov.nasa.larcfm.Util.Vect2;

public class PolycarpEdgeProximity {

	public static boolean near_edge(Vect2 segstart, Vect2 segend, Vect2 s, double BUFF) {
	    if (Math.abs(s.x-segstart.x)>2*BUFF && Math.abs(s.x-segend.x)>2*BUFF && Util.sign(s.x-segend.x)==Util.sign(s.x-segstart.x)) {
	    	return false;
	    		}
	    else if (Math.abs(s.y-segstart.y)>2*BUFF && Math.abs(s.y-segend.y)>2*BUFF && Util.sign(s.y-segend.y)==Util.sign(s.y-segstart.y)) {
	    	return false;
		}
		if (segstart.Sub(s).sqv()<Util.sq(BUFF) || (segend.Sub(s).sqv()<Util.sq(BUFF))) {
			return true;
		}
		// Compute the closest point to s of the line through the segment, and its distance to s.
		// This point is on the segment only if 0<=t<=1. Do not use the expanded quadratic form of
		// the distance. For a long segment (for example 1e7 m with BUFF = 0.1 m), its rounding
		// error can be larger than BUFF squared.
		Vect2 d = segend.Sub(segstart);
		double ap = d.sqv();
		if (ap>0) {
			double t = (s.Sub(segstart)).dot(d)/ap;
			if (0<=t && t<=1 && (s.Sub(segstart.AddScal(t,d))).sqv()<Util.sq(BUFF)) {
				return true;
			}
		}
		return false;
	}

	public static boolean segments_2D_close(Vect2 segstart1,Vect2 segend1,Vect2 segstart2,Vect2 segend2,double BUFF) {
		double segStartXDiff    = segstart1.x - segstart2.x;
		double segStartEndXDiff = segstart1.x - segend2.x;
		double segStartYDiff    = segstart1.y - segstart2.y;
		double segStartEndYDiff = segstart1.y - segend2.y;
		double segEndXDiff      = segend1.x - segend2.x;
		double segEndStartXDiff = segend1.x - segstart2.x;
		double segEndYDiff      = segend1.y - segend2.y;
		double segEndStartYDiff = segend1.y - segstart2.y;
		boolean segXApart  = (Math.abs(segStartXDiff)> 2*BUFF && Math.abs(segStartEndXDiff) > 2*BUFF &&
			      Math.abs(segEndXDiff)> 2*BUFF && Math.abs(segEndStartXDiff) > 2*BUFF &&
			      Util.sign(segStartXDiff) == Util.sign(segStartEndXDiff) &&
			      Util.sign(segEndXDiff) == Util.sign(segEndStartXDiff) && Util.sign(segStartXDiff) == Util.sign(segEndXDiff));
		boolean segYApart  = (Math.abs(segStartYDiff) > 2*BUFF && Math.abs(segStartEndYDiff) > 2*BUFF &&
			      Math.abs(segEndYDiff) > 2*BUFF && Math.abs(segEndStartYDiff) > 2*BUFF &&
			          Util.sign(segStartYDiff) == Util.sign(segStartEndYDiff) && Util.sign(segEndYDiff) == Util.sign(segEndStartYDiff) &&
			          Util.sign(segStartYDiff) == Util.sign(segEndYDiff));
		if (segXApart || segYApart) return false;
		else if (near_edge(segstart2,segend2,segstart1,BUFF)) return true; 
		else if (near_edge(segstart2,segend2,segend1,BUFF)) return true;
		else if (near_edge(segstart1,segend1,segstart2,BUFF)) return true;
		else if (near_edge(segstart1,segend1,segend2,BUFF)) return true;
		else if ((segend1.Sub(segstart1)).sqv()==0 || (segend2.Sub(segstart2)).sqv()==0) return false;
		// No endpoint is within BUFF of the other segment. Thus the segments are close if and only
		// if they cross. They cross if and only if the endpoints of each segment are on opposite
		// sides of the line through the other segment. This test replaces quad_min_unit_box. For a
		// long segment (for example 1e7 m with BUFF = 0.1 m), the rounding error of its quadratic
		// form can be larger than BUFF squared.
		Vect2 v=segend1.Sub(segstart1);
		Vect2 w=segend2.Sub(segstart2);
		double o1=v.det(segstart2.Sub(segstart1));
		double o2=v.det(segend2.Sub(segstart1));
		double o3=w.det(segstart1.Sub(segstart2));
		double o4=w.det(segend1.Sub(segstart2));
		return ((o1<0 && o2>0) || (o1>0 && o2<0)) && ((o3<0 && o4>0) || (o3>0 && o4<0));
	}

	public static Vect2 closest_point(Vect2 segstart, Vect2 segend, Vect2 s, double BUFFER) {
		if (segend.Sub(segstart).norm() <= BUFFER) return segstart;
		if (s.Sub(segstart).dot(segend.Sub(segstart)) <= 0) return segstart;
		if (s.Sub(segend).dot(segstart.Sub(segend)) <= 0) return segend;
		Vect2 normdir = segend.Sub(segstart).Scal(1/segend.Sub(segstart).norm());
		double tt = segstart.Sub(s).det(normdir);
		return s.Add(normdir.PerpR().Scal(tt));
	}
}
