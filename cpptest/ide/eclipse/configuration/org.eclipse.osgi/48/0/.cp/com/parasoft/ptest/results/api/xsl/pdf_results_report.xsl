<?xml version="1.0" encoding="utf-8"?>
<!-- in case of any change in xsl/xml file modify all connected xsl and xml files from this package  -->

<!--
  - $Id$
  -
  - (C) Copyright ParaSoft Corporation 2010. All rights reserved.
  - THIS IS UNPUBLISHED PROPRIETARY SOURCE CODE OF ParaSoft
  - The copyright notice above does not evidence any
  - actual or intended publication of such source code.
  -->
  
<xsl:stylesheet version="2.0"
    xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:fo="http://www.w3.org/1999/XSL/Format">
    <xsl:output method="xml" />

    <xsl:template match="/">
        <fo:root xmlns:fo="http://www.w3.org/1999/XSL/Format">
        
          <fo:layout-master-set>
            <!-- layout information -->
            <fo:simple-page-master master-name="simple"
                          page-height="29.7cm" 
                          page-width="21cm"
                          margin-top="1cm" 
                          margin-bottom="2cm" 
                          margin-left="2.5cm" 
                          margin-right="2.5cm">
              <fo:region-body margin-top="3cm"/>
              <fo:region-before extent="3cm"/>
              <fo:region-after extent="1.5cm"/>
            </fo:simple-page-master>
          </fo:layout-master-set>
          <!-- end: defines page layout -->

          <fo:page-sequence master-name="simple" master-reference="simple">
            <fo:flow flow-name="xsl-region-body">
            
              <!-- this defines a title -->
              <fo:block font-size="18pt" 
                    font-family="sans-serif" 
                    line-height="24pt"
                    space-after.optimum="15pt"
                    background-color="orange"
                    color="white"
                    text-align="center"
                    padding-top="3pt">
                Filler Document
              </fo:block>
        
              <!-- this defines normal text -->
              <fo:block font-size="12pt" 
                        font-family="sans-serif" 
                        line-height="15pt"
                        space-after.optimum="3pt"
                        text-align="justify">
                Hello World
              </fo:block>
        
            </fo:flow> <!-- closes the flow element-->
          </fo:page-sequence> <!-- closes the page-sequence -->
        </fo:root>
    </xsl:template>
</xsl:stylesheet>

<!--
  - $Author: tsaucedo $          $Locker:  $
  - $Date: 2007-10-30 15:49:53 $
  - $Log: not supported by cvs2svn $
  -
  -->