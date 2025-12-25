<?xml version="1.0"?>
<!-- in case of any change in xsl/xml file modify all connected xsl and xml files from this package  -->

<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:textutil="textutil" xmlns:graph="graph" xmlns:results="results" xmlns:execdetails="execdetails" extension-element-prefixes="saxon">
	<xsl:script language="java" implements-prefix="graph" src="java:com.parasoft.ptest.results.api.reports.UChartCreator, ptest.results.api, Version=1.0.0.0, Culture=neutral, PublicKeyToken=f87c630039f0edc2"/>
	<xsl:script language="java" implements-prefix="textutil" src="java:com.parasoft.ptest.results.api.reports.UReportTextUtil, ptest.results.api, Version=1.0.0.0, Culture=neutral, PublicKeyToken=f87c630039f0edc2"/>
	<xsl:script language="java" implements-prefix="execdetails" src="java:com.parasoft.ptest.results.api.reports.UTestExecDetailsCreator, ptest.results.api, Version=1.0.0.0, Culture=neutral, PublicKeyToken=f87c630039f0edc2"/>
	<xsl:variable name="globalIndex" select="0" saxon:assignable="yes"/>
	<xsl:variable name="globalDummy" saxon:assignable="yes"/>
    <xsl:output indent="yes" saxon:indent-spaces="0" method="html"/>
    <xsl:key name="execViolKey" match="ExecViol" use="@testId"/>
    <xsl:include href="results_report.xsl" />
</xsl:stylesheet>
