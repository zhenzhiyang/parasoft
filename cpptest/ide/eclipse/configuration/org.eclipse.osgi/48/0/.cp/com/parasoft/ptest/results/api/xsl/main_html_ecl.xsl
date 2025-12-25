<?xml version="1.0"?>
<!-- in case of any change in xsl/xml file modify all connected xsl and xml files from this package  -->

<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:textutil="textutil" xmlns:graph="graph" xmlns:results="results" xmlns:execdetails="execdetails" extension-element-prefixes="saxon">
	<xsl:script language="java" implements-prefix="graph" src="java:com.parasoft.ptest.results.api.reports.UChartCreator"/>
	<xsl:script language="java" implements-prefix="textutil" src="java:com.parasoft.ptest.results.api.reports.UReportTextUtil"/>
	<xsl:script language="java" implements-prefix="execdetails" src="java:com.parasoft.ptest.results.api.reports.UTestExecDetailsCreator"/>
	
    <xsl:variable name="globalIndex" select="0" saxon:assignable="yes"/>
    <xsl:variable name="globalDummy" saxon:assignable="yes"/>
    <xsl:output indent="yes" saxon:indent-spaces="0" method="html"/>    
    <xsl:key name="execViolKey" match="ExecViol" use="@testId"/>
    <xsl:include href="results_report.xsl" />
</xsl:stylesheet>
