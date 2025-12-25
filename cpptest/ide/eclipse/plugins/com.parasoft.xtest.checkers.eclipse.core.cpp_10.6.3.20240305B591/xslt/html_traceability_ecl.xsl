<?xml version="1.0"?>
<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:graph="graph" xmlns:results="results" xmlns:execdetails="execdetails" xmlns:textutil="textutil" extension-element-prefixes="saxon">
    <xsl:script language="java" implements-prefix="graph" src="java:com.parasoft.ptest.results.api.reports.UChartCreator"/>
    <xsl:script language="java" implements-prefix="execdetails" src="java:com.parasoft.ptest.results.api.reports.UTestExecDetailsCreator"/>
    <xsl:script language="java" implements-prefix="textutil" src="java:com.parasoft.ptest.results.api.reports.UReportTextUtil"/>
    <xsl:variable name="globalIndex" select="0" saxon:assignable="yes"/>    
    <xsl:variable name="globalDummy" saxon:assignable="yes"/>   
    <xsl:output method="html"/>
    <xsl:key name="execViolKey" match="ExecViol" use="@testId"/>
    <xsl:include href="html_traceability.xsl" />
</xsl:stylesheet>