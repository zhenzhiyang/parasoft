<!--
Each test case data is stored to different file. 
File name is based on test case name.

CSV details (field separator: ',' - modify 'separator' variable to change):
* Data source row (0 if no data source used)
* Status (PASSED|FAILED)
* Test case details (use testCaseDetailsFilter to filter datails)

Variables:

separator - CSV fields separator (default is ',')
lineBreak - CSV line separator (default is LF)
testCaseDetailsFilter - test case details columns configuration. Comma separated list, support regexp.
testCaseDetailSeparator - test case details name/value separator. 

Notes for additional test case details fields:

  - all details fields are enclosed with quotas
  - each quota character inside details is escaped by adding additional quota char (" -> "")
  -->
<!-- C++test internal parameters begin, do not edit or remove -->
<!-- DISABLE_SEPARATE_VM_EXECUTION -->
<!-- C++test internal parameters end -->
<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:redirect="http://xml.apache.org/xalan/redirect" xmlns:graph="graph" xmlns:results="results" xmlns:reportutil="reportutil" xmlns:execdetails="execdetails" xmlns:textutil="textutil" extension-element-prefixes="redirect saxon">
	<xsl:output method="html"/>
	<xsl:param name="output_dir"/>
    <xsl:script language="java" implements-prefix="textutil" src="java:com.parasoft.ptest.results.api.reports.UReportTextUtil"/>
    <xsl:script language="java" implements-prefix="execdetails" src="java:com.parasoft.ptest.results.api.reports.UTestExecDetailsCreator"/>

    <!-- Test Case Details filter -->
    <xsl:variable name="testCaseDetailsFilter">.*</xsl:variable>

    <!-- Test Case Details key/value separator, default value is '=' -->
    <xsl:variable name="testCaseDetailSeparator"><xsl:text>=</xsl:text></xsl:variable>

    <!-- CSV line break variable -->
    <xsl:variable name="lineBreak"><xsl:text>&#10;</xsl:text></xsl:variable>
    
    <!-- CSV fields separator -->
    <xsl:variable name="separator"><xsl:text>,</xsl:text></xsl:variable>
    
    <xsl:variable name="globalDummy" saxon:assignable="yes"/>
    <xsl:variable name="globalTestSuiteName" saxon:assignable="yes"/>
    <xsl:variable name="globalProjectName" saxon:assignable="yes"/>
    <xsl:variable name="firstRow" saxon:assignable="yes">1</xsl:variable>
    <xsl:strip-space elements="*"/>

    <xsl:template match="/">
	    <xsl:apply-templates select="ResultsSession/ExecutedTestsDetails/Total"/>
    </xsl:template>

    <xsl:template match="ResultsSession/ExecutedTestsDetails/Total">
	    <HTML><BODY style="font-family:arial">
	    <saxon:assign name="globalDummy" select="execdetails:initExtension('CppTestExecutionDetailsProvider', '')"/>
            <saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('setSeparator', $testCaseDetailSeparator)"/>
            <xsl:text>CSV files generated to </xsl:text><xsl:value-of select="$output_dir"/><xsl:text> directory.</xsl:text><BR/><BR/>
	    <xsl:apply-templates select="Project"/>
	    <saxon:assign name="globalDummy" select="execdetails:finalizeExtension('')"/>
            </BODY></HTML>
    </xsl:template>

    <xsl:template match="Project">
        <saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('setProjectName',@name)"/>
        <saxon:assign name="globalProjectName" select="@name"/>
        <xsl:apply-templates select="TestSuite"/>
    </xsl:template>

    <xsl:template match="TestSuite">
        <saxon:assign name="globalTestSuiteName" select="@name"/>
        <xsl:apply-templates select="Test"/>
        <xsl:apply-templates select="TestSuite"/>
    </xsl:template>

    <xsl:template match="Test">
	<xsl:variable name="filename" saxon:assignable="yes" select="concat($output_dir, translate(@name, ':', '_'), '.csv')"/>
	<P><xsl:text>CSV report for </xsl:text><B><xsl:value-of select="@name"/>:</B><BR/>
        <xsl:document href="{$filename}">
        <xsl:if test="((@pass + @fail) > 1)">
            <!-- handle data sources -->
            <xsl:variable name="static_details" saxon:assignable="yes"></xsl:variable>
            <xsl:variable name="dynamic_details" saxon:assignable="yes"></xsl:variable>
	    <saxon:assign name="globalDummy" select="execdetails:setTestCaseExtension(@id, @pass + @fail)"/>
	    <xsl:text>ROW,STATUS</xsl:text>
	    <xsl:call-template name="header"/>
            <xsl:value-of select="$lineBreak"/>
            <saxon:while test="execdetails:getBooleanFromExtension('hasMoreDataSourceTestCases','')">
		<saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('moveToNextDataSourceTestCase','')"/>
                <xsl:call-template name="executed_test_case">
                    <xsl:with-param name="dsIter"><xsl:value-of select="execdetails:getIntFromExtension('getDataSourceIteration','')"/></xsl:with-param>
                    <xsl:with-param name="fail" select="execdetails:getBooleanFromExtension('isDataSourceTestCaseFailed','')"/>
	        </xsl:call-template>
                <xsl:value-of select="$lineBreak"/>
            </saxon:while>
        </xsl:if>
        <xsl:if test="(not((@pass + @fail) > 1))">
            <!-- no data sources -->
            <saxon:assign name="globalDummy" select="execdetails:setTestCaseExtension(@id, 1)"/>
	    <xsl:text>ROW,STATUS</xsl:text>
	    <xsl:call-template name="header"/>
            <xsl:value-of select="$lineBreak"/>
            <xsl:call-template name="executed_test_case">
                <xsl:with-param name="dsIter" select="0"/>
                <xsl:with-param name="fail" select="@fail > 0"/>
            </xsl:call-template>
        </xsl:if>
        </xsl:document>
	<A href="{$filename}"><xsl:value-of select="$filename"/></A></P>
    </xsl:template>

    <!-- Output executed test case data -->
    <xsl:template name="executed_test_case">
        <xsl:param name="dsIter"/>
        <xsl:param name="fail"/>

        <xsl:value-of select="$dsIter"/><xsl:value-of select="$separator"/>
        <xsl:variable name="status_capital" saxon:assignable="yes">PASSED</xsl:variable>
        <xsl:if test="$fail">
            <saxon:assign name="status_capital">FAILED</saxon:assign>
        </xsl:if>
        <xsl:value-of select="$status_capital"/>
        <xsl:if test="execdetails:getBooleanFromExtension('hasMoreDynamicDetails','')">
            <xsl:call-template name="executed_test_details"/>
        </xsl:if>
    </xsl:template>

    <xsl:template name="header">
            <xsl:variable saxon:assignable="yes" name="hfilter" select="$testCaseDetailsFilter"/>
            <xsl:variable saxon:assignable="yes" name="hfilter_entry" value=""/>
            <xsl:if test="string-length($hfilter) > 0">
            <saxon:while test="string-length($hfilter) > 0">
            <xsl:choose>
                <xsl:when test="contains($hfilter, ',')">
                    <saxon:assign name="hfilter_entry" select="substring-before($hfilter, ',')"/>
                    <saxon:assign name="hfilter" select="substring-after($hfilter, ',')"/>
                </xsl:when>
                <xsl:otherwise>
                    <saxon:assign name="hfilter_entry" select="$hfilter"/>
                    <saxon:assign name="hfilter"></saxon:assign>
                </xsl:otherwise>
                </xsl:choose>
                <saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('prepareHeader', $hfilter_entry)"/>
	    </saxon:while>
	    <saxon:while test="execdetails:getBooleanFromExtension('hasMoreHeaders', '')">
	        <xsl:value-of select="$separator"/><xsl:value-of select="execdetails:getStringFromExtension('getHeader','')"/>    
	    </saxon:while>	    
            </xsl:if>	    
    </xsl:template>

    <xsl:template name="executed_test_details">
        <saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('collectHeaderMatchedDynamicDetailTxt','')"/>
        <saxon:while test="execdetails:getBooleanFromExtension('hasMoreMatchedDynamicDetailTxt','')">
            <xsl:call-template name="text_details">
		<xsl:with-param name="text" select="execdetails:getStringFromExtension('getMatchedDynamicDetailTxt','')"/>
            </xsl:call-template>
        </saxon:while>
    </xsl:template>

    <xsl:template name="executed_test_details_filtered">
            <xsl:variable saxon:assignable="yes" name="filter" select="$testCaseDetailsFilter"/>
            <xsl:variable saxon:assignable="yes" name="filter_entry" value=""/>
            <xsl:if test="string-length($filter) > 0">
            <saxon:while test="string-length($filter) > 0">
            <xsl:choose>
                <xsl:when test="contains($filter, ',')">
                    <saxon:assign name="filter_entry" select="substring-before($filter, ',')"/>
                    <saxon:assign name="filter" select="substring-after($filter, ',')"/>
                </xsl:when>
                <xsl:otherwise>
                    <saxon:assign name="filter_entry" select="$filter"/>
                    <saxon:assign name="filter"></saxon:assign>
                </xsl:otherwise>
                </xsl:choose>
                <saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('collectMatchedDynamicDetailTxt', $testCaseDetailSeparator)"/>
                <saxon:while test="execdetails:getBooleanFromExtension('hasMoreMatchedDynamicDetailTxt','')">
                    <xsl:call-template name="text_details">
                        <xsl:with-param name="text" select="execdetails:getStringFromExtension('getMatchedDynamicDetailTxt','')"/>
                    </xsl:call-template>
                </saxon:while>
            </saxon:while>
            </xsl:if>
    </xsl:template>

    <!-- Output single test detail -->
    <xsl:template name="text_details">
	<xsl:param name="text"/>
	<xsl:variable name="key" select="substring-before($text, '=')"/>
        <xsl:value-of select="$separator"/>
        <xsl:text>&quot;</xsl:text>
        <xsl:choose>
            <xsl:when test="contains($text, '&quot;')">
            <xsl:call-template name="escape_quotes">
                <xsl:with-param name="string" select="$text"/>
            </xsl:call-template>
            </xsl:when>
            <xsl:otherwise>
                <xsl:value-of select="$text"/>
            </xsl:otherwise>
        </xsl:choose>
    	<xsl:text>&quot;</xsl:text>
    </xsl:template>

    <!-- Escape quota characters-->
    <xsl:template name="escape_quotes">
       <xsl:param name="string" />
       <xsl:value-of select="substring-before( $string, '&quot;' )" />
       <xsl:text>""</xsl:text>
       <xsl:variable name="substring_after_first_quote" select="substring-after( $string, '&quot;' )" />
       <xsl:choose>
           <xsl:when test="not( contains( $substring_after_first_quote, '&quot;' ) )">
               <xsl:value-of select="$substring_after_first_quote" />
           </xsl:when>
           <xsl:otherwise>
           <xsl:call-template name="escape_quotes">
               <xsl:with-param name="string" select="$substring_after_first_quote"/>
           </xsl:call-template>
           </xsl:otherwise>
       </xsl:choose>
    </xsl:template>
</xsl:stylesheet>

