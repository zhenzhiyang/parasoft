<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:graph="graph" xmlns:results="results" xmlns:execdetails="execdetails" xmlns:textutil="textutil" extension-element-prefixes="saxon">
<!-- DISABLE_SEPARATE_VM_EXECUTION -->
    <xsl:script language="java" implements-prefix="execdetails" src="java:com.parasoft.ptest.results.api.reports.UTestExecDetailsCreator"/>

    <xsl:output method="text" omit-xml-declaration="yes" indent="no" />
    
    <xsl:variable name="globalDummy" saxon:assignable="yes"/>   

    <xsl:template match="text()"/>
    
    <xsl:template match="/">
        <data><xsl:apply-templates/></data>
    </xsl:template>

    <!-- For each project with executed test cases -->
    <xsl:template match="/ResultsSession/ExecutedTestsDetails//Project">
        <!-- Set information about current project -->
        <saxon:assign name="globalDummy" select="execdetails:setProjectName(./@name)"/>
        
        <data><xsl:apply-templates/></data>
    </xsl:template>

    <!-- For each executed test case -->
    <xsl:template match="/ResultsSession/ExecutedTestsDetails//Test">
        <!-- Set information about current test case -->
        <saxon:assign name="globalDummy" select="execdetails:setTestCase(@id, (@fail + @pass))"/>
        
        <xsl:text>Test case: </xsl:text><xsl:value-of select="./@name"/><xsl:text>&#x0a;</xsl:text>
        
        <!-- Iterate through static details -->
        <saxon:while test="execdetails:hasMoreStaticDetails()">
            <!-- Load next static detail -->
            <saxon:assign name="globalDummy" select="execdetails:moveToNextStaticDetail()"/>
                <!-- Print static detail -->
                <xsl:text>    </xsl:text><xsl:value-of select="execdetails:getStaticDetail()"/><xsl:text>&#x0a;</xsl:text>
        </saxon:while>

        <!-- Iterate through dynamic details -->
        <saxon:while test="execdetails:hasMoreDynamicDetails()">
            <!-- Load next dynamic detail -->
            <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetail()"/>
                
            <!-- Print dynamic detail text and severity (when > -1) -->
            <xsl:text>    </xsl:text><xsl:value-of select="execdetails:getDynamicDetailTxt()"/> 
            <xsl:if test="execdetails:getDynamicDetailSeverity() &gt; -1">
                <xsl:text> (sev. </xsl:text><xsl:value-of select="execdetails:getDynamicDetailSeverity()"/><xsl:text>)</xsl:text>
            </xsl:if>
            <xsl:text>&#x0a;</xsl:text>
                
            <!-- Iterate through dynamic detail stack trace -->
            <saxon:while test="execdetails:hasMoreDynamicDetailStackTraceElements()">
                <!-- Load next stack trace element -->
                <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetailStackTraceElement()"/>
                    
                <!-- Print stack trace element -->
                <xsl:text>        </xsl:text><xsl:value-of select="execdetails:getDynamicDetailStackTraceElement()"/><xsl:text>&#x0a;</xsl:text>
            </saxon:while>
        </saxon:while>

        <!-- If this is data source test case -->
        <xsl:if test="@fail + @pass &gt; 1">
            <!-- Iterate through data source iterations -->
            <saxon:while test="execdetails:hasMoreDataSourceTestCases()">
                <!-- Load next data source iteration -->
                <saxon:assign name="globalDummy" select="execdetails:moveToNextDataSourceTestCase()"/>
            
                <!-- Print data source iteration number -->
                <xsl:text>    Data source iteration: </xsl:text><xsl:value-of select="execdetails:getDataSourceIteration()"/><xsl:text>&#x0a;</xsl:text>
            
                <!-- Iterate through static details -->
                <saxon:while test="execdetails:hasMoreStaticDetails()">
                    <!-- Load next static detail -->
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextStaticDetail()"/>
                        <!-- Print static detail -->
                        <xsl:text>        </xsl:text><xsl:value-of select="execdetails:getStaticDetail()"/><xsl:text>&#x0a;</xsl:text>
                </saxon:while>

                <!-- Iterate through dynamic details -->
                <saxon:while test="execdetails:hasMoreDynamicDetails()">
                    <!-- Load next dynamic detail -->
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetail()"/>
                
                    <!-- Print dynamic detail text and severity (when > -1) -->
                    <xsl:text>        </xsl:text><xsl:value-of select="execdetails:getDynamicDetailTxt()"/> 
                    <xsl:if test="execdetails:getDynamicDetailSeverity() &gt; -1">
                        <xsl:text> (sev. </xsl:text><xsl:value-of select="execdetails:getDynamicDetailSeverity()"/><xsl:text>)</xsl:text>
                    </xsl:if>
                    <xsl:text>&#x0a;</xsl:text>
                
                    <!-- Iterate through dynamic detail stack trace -->
                    <saxon:while test="execdetails:hasMoreDynamicDetailStackTraceElements()">
                        <!-- Load next stack trace element -->
                        <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetailStackTraceElement()"/>
                    
                        <!-- Print stack trace element -->
                        <xsl:text>            </xsl:text><xsl:value-of select="execdetails:getDynamicDetailStackTraceElement()"/><xsl:text>&#x0a;</xsl:text>
                    </saxon:while>
                </saxon:while>
            
                <!-- Print status of the data source iteration -->
                <xsl:variable name="status" saxon:assignable="yes">Passed</xsl:variable>
                <xsl:if test="not(execdetails:isDataSourceTestCaseFailed())">
                    <xsl:text>        STATUS: Passed&#x0a;</xsl:text>
                </xsl:if>        
                <xsl:if test="execdetails:isDataSourceTestCaseFailed()">
                    <xsl:text>        STATUS: Failed&#x0a;</xsl:text>
                </xsl:if>        
            </saxon:while>
        </xsl:if>
        
        <!-- If this is regular test case -->
        <xsl:if test="not(@fail + @pass &gt; 1)">
            <xsl:if test="@pass = 1">
                <xsl:text>    STATUS: Passed&#x0a;</xsl:text>
            </xsl:if>        
            <xsl:if test="@fail = 1">
                <xsl:text>    STATUS: Failed&#x0a;</xsl:text>
            </xsl:if>        
        </xsl:if>
        
    </xsl:template>

</xsl:stylesheet>