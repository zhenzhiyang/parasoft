<?xml version="1.0"?>
<!-- in case of any change in xsl/xml file modify all connected xsl and xml files from this package -->

<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:graph="graph" xmlns:results="results" extension-element-prefixes="saxon">
   
    <!-- =================  print metrics menu ============================ -->
    
    <xsl:template name="display_metrics_menu">
    
    <xsl:if test="($metrics) > 0">
    <xsl:call-template name="display_linked_menu_item">
  	 <xsl:with-param name="text" select="$RES_PARAMETER_METRICS" />
     <xsl:with-param name="link" select="'#met'" />
    </xsl:call-template>	       
    </xsl:if>
    </xsl:template>

    <!-- =================  print metrics ============================ -->
    
    <xsl:template name="display_metrics">
    <xsl:if test="($metrics_nmb) > 0">
    <br/>
    <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
    	<xsl:call-template name="metrics_header"/>
    	<xsl:call-template name="global_metrics"/>
    <br/>
    </xsl:if>
    </xsl:if>
    </xsl:template>    
	
    <!-- =================  print metrics header ============================ -->
    
    <xsl:template name="metrics_header">
       <a name="met"></a>
       <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
          <xsl:if test="($report_format_mode='pdf')">
             <xsl:attribute name="cols">100%</xsl:attribute>
          </xsl:if>
          <tr>
             <td>
                <table width="100%" border="0" cellpadding="0" cellspacing="0">
                   <xsl:if test="($report_format_mode='pdf')">
                      <xsl:attribute name="cols">100%</xsl:attribute>
                   </xsl:if>               
                   <tr>
                      <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
                         <td width="40%"></td>
                      </xsl:if>
                      <td align="center" width="20%">
                         <div class="small_header">
                            <xsl:value-of select="$RES_PARAMETER_METRICS"/>
                         </div>
                      </td>       
                      <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                         <td align="right"  width="40%">
                            <xsl:variable name="expand_metrics_details" select="'javascript:expandMetricsDetails()'"/>   
                            <xsl:variable name="collapse_metrics_details" select="'javascript:collapseMetricsDetails()'"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="standard_link_ref">
                               <xsl:with-param name="href" select="$expand_metrics_details"/>
                               <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
                               <xsl:with-param name="class">gray_link</xsl:with-param>
                               <xsl:with-param name="id" select="expand_metrics_details"/>
                               <xsl:with-param name="email_class">red2</xsl:with-param>
                            </xsl:call-template>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="standard_link_ref">
                               <xsl:with-param name="href" select="$collapse_metrics_details"/>
                               <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
                               <xsl:with-param name="class">gray_link</xsl:with-param>
                               <xsl:with-param name="id" select="collapse_metrics_details"/>
                               <xsl:with-param name="email_class">red2</xsl:with-param>
                            </xsl:call-template>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="back_to_top"/>
                         </td>
                      </xsl:if> 
                   </tr>
                </table>
             </td>
          </tr>
       </table>
    </xsl:template>
    
    <!-- =================  global_metrics ============================ -->
    
    <xsl:template name="global_metrics">
    <xsl:if test="not($metrics_nmb > 0)">
        <xsl:if test="$metrics_inv_symbols = 'true'">
        <b><xsl:value-of select="$RES_PARAMETER_NO_ESTIMABLE_CONTEXT"/></b>
        </xsl:if>
        <xsl:if test="not($metrics_inv_symbols = 'true')">
        <b><xsl:value-of select="$RES_PARAMETER_NOT_SUPPORTED_SYMBOLS_DURING_ESTIMATION"/></b>
        </xsl:if>
    </xsl:if>
    <xsl:if test="($metrics_nmb > 0)">
    <xsl:if test="$metrics_inv_symbols = 'true'">
        <b><xsl:value-of select="$RES_PARAMETER_INVALID_SYMBOLS_DURING_ESTIMATION"/></b><br/><br/>
    </xsl:if>
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
       <xsl:if test="($report_format_mode='pdf')">
          <xsl:attribute name="cols">100%</xsl:attribute>
       </xsl:if>
    
    
    <xsl:variable name="containsAnyData" saxon:assignable="yes">false</xsl:variable>
    <xsl:variable name="infosListCheck" select="/ResultsSession/Metrics/Metric//Info[@disp]"/>
    <xsl:variable name="curr_symbol" saxon:assignable="yes"/>
	<xsl:for-each select="$infosListCheck">             
       <xsl:if test="not((@elem) = ($curr_symbol))">
          <saxon:assign name="curr_symbol" select="@elem"/>
          <xsl:variable name="infosListForSymbol" select="$infosListCheck[@elem=($curr_symbol)]"/>
          <xsl:if test="count($infosListForSymbol) > 0">
             <saxon:assign name="containsAnyData">true</saxon:assign>
          </xsl:if>
       </xsl:if>
    </xsl:for-each>
        
    <xsl:if test="($containsAnyData = 'false')">
    <tr>
    <td>
    	<xsl:value-of select="$RES_NO_METRICS"/>
   	</td>    	
   	</tr>
    </xsl:if>
    <xsl:if test="($containsAnyData = 'true')">
    <tr>
    <td>                 
       <xsl:call-template name="metrics_tree"/>       
    </td>
    </tr>
    <tr>
    <td>    
    </td>
    </tr>
    </xsl:if>          
    </table>
    </xsl:if>
    </xsl:template>      
   
   <!-- =================  metrics tree ============================ -->
   
   <xsl:template name="metrics_tree">                     
      <table class="singleborder" width='100%' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
         <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
         </xsl:if>
         <tr bgcolor='{$cs_bcolor}' bordercolor='{$cs_bdrcolor}' class="details" cellspacing="0">
            <td class="singleborder" align='center' width="40%">                  
               Metric name
            </td>            
            <td class="singleborder" align='center' width="10%">                  
               Sum
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Number of items
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Mean
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Std. Deviation
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Maximum
            </td>         
            <td class="singleborder" align='center' width="10%">                  
               Extreme
            </td>
         </tr>
         <tr>
            <td class="singleborder" style="padding-left:5px; padding-right:5px" colspan="7" width="100%">
               <xsl:variable name="breakMode" select="boolean(count(/ResultsSession/Metrics//Metric//Info) &gt; $breakingThreshold)"/>
               <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
                  <xsl:if test="($report_format_mode='pdf')">
                     <xsl:attribute name="pdfpadding">0</xsl:attribute>
                  </xsl:if>
                  <saxon:assign name="globalIndex" select="0"/>
                  <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
                  <xsl:if test="(@col=$red_color)">
                     <saxon:assign name="font_style" select ="'red'"/>
                  </xsl:if>

                  <xsl:for-each select="/ResultsSession/Metrics/Metric">                     
                     <li id="metrics_foldheader">
                        <table width="100%" class="details" cellpadding='0' cellspacing='0'>
                           <xsl:if test="($report_format_mode='pdf')">
                              <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
                           </xsl:if>
                           <tr>
                              <td align='left' border='0' bordercolor='{$cs_bdrcolor}' width="40%">                                 
                                 <xsl:if test="not($report_type = $email_report) and not($report_format_mode='pdf')">                     
                                    <font color="{$expand_color}">+</font>
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                 </xsl:if>                                  
                                 <xsl:if test="string-length(@col) > 0">
                                    <font class="{$font_style}"><b><xsl:value-of select="@name"/></b></font>                  
                                 </xsl:if>
                                 <xsl:if test="string-length(@col) = 0">
                                    <b><xsl:value-of select="@name"/></b>                  
                                 </xsl:if>
                                 
                              </td>
                             <xsl:call-template name="metricColumnValues">
                               <xsl:with-param name="aggType" select="@aggType"/>
                             </xsl:call-template>
                           </tr>
                        </table>
                     </li>
                     <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
                        <xsl:if test="($report_format_mode='pdf')">
                           <xsl:attribute name="pdfpadding">0</xsl:attribute>
                        </xsl:if>
                        <xsl:for-each select="./Info">
                           <xsl:call-template name="metrics_tree_node">
                              <xsl:with-param name="depth" select="1"/>
                              <xsl:with-param name="breakMode" select="$breakMode"/>
                              <xsl:with-param name="aggType" select="../@aggType"/>
                              <xsl:with-param name="canBreakHere" select="false"/>
                           </xsl:call-template>
                        </xsl:for-each>
                     </ul>
                  </xsl:for-each>
               </ul>
            </td>
         </tr>
      </table>
   </xsl:template>
   
   <!-- =================  metrics tree node ============================ -->
   
   
   <xsl:template name="metrics_tree_node">
      <xsl:param name="depth"/>
      <xsl:param name="breakMode"/>
      <xsl:param name="aggType"/>
      <xsl:param name="canBreakHere"/>
      
      <xsl:variable name="li_id" saxon:assignable="yes">metrics_foldheader</xsl:variable>
      <xsl:variable name="isExpandable" select="count(./Info)>0"/>
      <xsl:if test="not($isExpandable)">
         <saxon:assign name="li_id">item</saxon:assign>
      </xsl:if>      
      <li id="{$li_id}">
         <table width="100%" class="details" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <tr>
               <td align='left' width="40%">
                  <xsl:if test="($report_format_mode='pdf')">
                     <xsl:call-template name="make_indentation">
                        <xsl:with-param name="indentation" select="$depth * 1"/>
                     </xsl:call-template>                                    
                  </xsl:if>   
                  <xsl:if test="not($report_format_mode='pdf')">
                     <xsl:call-template name="make_indentation">
                        <xsl:with-param name="indentation" select="$depth * 4"/>
                     </xsl:call-template>
                  </xsl:if>
                  <xsl:if test="($isExpandable = 'true') and (not($report_type = $email_report)) and not($report_format_mode='pdf')">                     
                     <font color="{$expand_color}">+</font>
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                  </xsl:if>
                  <xsl:if test="not($isExpandable = 'true')">
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                  </xsl:if>
                 <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
                 <xsl:if test="(@col=$red_color)">
                    <saxon:assign name="font_style" select ="'red'"/>
                 </xsl:if>
                  
                  <xsl:if test="($depth > '0') and ($depth &lt; '3')">
                     <xsl:if test="string-length(@col) > 0">
                        <font class="{$font_style}"><b><xsl:value-of select="@elem"/></b></font>                  
                     </xsl:if>
                     <xsl:if test="string-length(@col) = 0">
                        <b><xsl:value-of select="@elem"/></b>                  
                     </xsl:if>
                  </xsl:if>
                  <xsl:if test="($depth > '2')">
                     <xsl:if test="string-length(@col) > 0">
                        <font class="{$font_style}"><xsl:value-of select="@elem"/></font>                  
                     </xsl:if>
                     <xsl:if test="string-length(@col) = 0">
                        <xsl:value-of select="@elem"/>                  
                     </xsl:if>                     
                  </xsl:if>
               </td>
              <xsl:call-template name="metricColumnValues">
                <xsl:with-param name="aggType" select="$aggType"/>
              </xsl:call-template>
            </tr>
         </table>
         <saxon:assign name="globalIndex" select="$globalIndex + 1"/>
      </li>
      <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
         <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="pdfpadding">0</xsl:attribute>
         </xsl:if>
         <xsl:if test="$depth > '1' and (not($report_type = $email_report))">
            <xsl:attribute name="style">padding-left: 0px; display:none</xsl:attribute>            
         </xsl:if>
         <xsl:variable name="numberChildren" select="count(./Info)"/>                        
         <xsl:variable name="childCounter" select="0" saxon:assignable="yes"/>
         <xsl:for-each select="./Info">
            <saxon:assign name="childCounter" select="$childCounter + 1"/>  
            <xsl:call-template name="metrics_tree_node">
               <xsl:with-param name="depth" select="$depth + 1"/>
               <xsl:with-param name="breakMode" select="$breakMode"/>
               <xsl:with-param name="aggType" select="$aggType"/>
               <xsl:with-param name="canBreakHere" select="not(boolean($childCounter = $numberChildren))"/>
            </xsl:call-template>
         </xsl:for-each>
      </ul>
      <xsl:if test="($report_format_mode='pdf')">
         <xsl:if test="$canBreakHere">
            <xsl:if test="count(./Info) &gt; 0">
               <xsl:if test="$breakMode">
                  <xsl:if test="$globalIndex &gt; $breakingSize">
                     <BREAK-TABLE />
                     <saxon:assign name="globalIndex" select="0" />
                  </xsl:if>
               </xsl:if>
            </xsl:if>
         </xsl:if>
      </xsl:if>
   </xsl:template>
   
   <!-- =================  metrics column values ============================ -->
   
   <xsl:template name="metricColumnValues">
     <xsl:param name="aggType"/>     
      <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
      <xsl:if test="(@col=$red_color)">
           <saxon:assign name="font_style" select ="'red'"/>
      </xsl:if>
      <td align='right' width="10%">                  
         <xsl:if test="string-length(@val) > 0">
            <xsl:if test="($aggType = 'SUM')">
              <xsl:if test="string-length(@col) > 0">
                 <font class="{$font_style}"><b><xsl:value-of select="@val"/></b></font>                  
              </xsl:if>
              <xsl:if test="string-length(@col) = 0">
                 <b><xsl:value-of select="@val"/></b>                  
              </xsl:if>
            </xsl:if>
         </xsl:if>
         <xsl:if test="string-length(@val) = 0">
            <xsl:if test="string-length(@col) > 0">
               <font class="{$font_style}"><b><xsl:value-of select="@sum"/></b></font>                  
            </xsl:if>
            <xsl:if test="string-length(@col) = 0">
               <b><xsl:value-of select="@sum"/></b>                  
            </xsl:if>
         </xsl:if>
      </td>
      <td align='right' width="10%">         
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@noi"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@noi"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">        
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@avg"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@avg"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">                  
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@stddev"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@stddev"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">

        <xsl:if test="string-length(@val) > 0">
          <xsl:if test="($aggType = 'MAX')">
            <xsl:if test="string-length(@col) > 0">
              <font class="{$font_style}"><b><xsl:value-of select="@val"/></b></font>
            </xsl:if>
            <xsl:if test="string-length(@col) = 0">
              <b><xsl:value-of select="@val"/></b>
            </xsl:if>
          </xsl:if>
        </xsl:if>

        <xsl:if test="string-length(@val) = 0">
          <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@max"/></b></font>                  
          </xsl:if>
          <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@max"/></b>                  
          </xsl:if>
        </xsl:if>
      </td>
      <td align='right' width="10%">
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@extr"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@extr"/></b>                  
         </xsl:if>
      </td>
   </xsl:template>
        
    <!-- =================  print metric items ============================ -->
    
    <xsl:template name="metric_items">
       <xsl:param name="infosList"/>
       <xsl:param name="metrics"/>
       <xsl:param name="depth"/>
       <xsl:param name="indentation"/>  
    
       <xsl:variable name="curr_symbol" saxon:assignable="yes"/>                                                                
       <xsl:for-each select="$infosList">
          <xsl:sort select="@disp"/>
          <xsl:sort select="@elem"/>
    
          <xsl:if test="not((@elem) = ($curr_symbol))">
             <saxon:assign name="curr_symbol" select="@elem"/>           
             <xsl:variable name="infosListForSymbol" select="$infosList[@elem=($curr_symbol)]"/>
         
             <xsl:call-template name="metric_values">
			    <xsl:with-param name="infosList" select="$infosListForSymbol"/>
			    <xsl:with-param name="depth" select="$depth"/>
                <xsl:with-param name="metrics" select="$metrics"/>                
			    <xsl:with-param name="indentation" select="$indentation"/>
             </xsl:call-template>
          </xsl:if>
       
       </xsl:for-each>

    </xsl:template>
    
    <!-- =================  print metric values ============================ -->
    
    <xsl:template name="metric_values">
       <xsl:param name="infosList"/>
       <xsl:param name="depth"/>
       <xsl:param name="metrics"/>
       <xsl:param name="indentation"/>       
		
       <xsl:variable name="symbol_name" select="@elem"/>
       <tr>
          <td border='1' bordercolor='{$cs_bdrcolor}'><xsl:value-of select="($indentation)" disable-output-escaping="yes"/>
       <xsl:if test="($depth = '0')">                 
          <b><xsl:value-of select="$symbol_name"/></b>
       </xsl:if>
       <xsl:if test="($depth > '0')">                 
          <xsl:value-of select="$symbol_name"/>
       </xsl:if>
       </td>       
       
       <xsl:variable name="currMetricId" saxon:assignable="yes"/>
       <xsl:for-each select="$metrics">
  	    <xsl:variable name="aggType" select="@aggType"/>
     	  <xsl:variable name="metricId" select="@id"/>
          <xsl:variable name="value" saxon:assignable="yes"/>              
          <xsl:for-each select="$infosList">
             <saxon:assign name="currMetricId" select="results:getMetricIdForInfo($depth,.)"/>
             <xsl:if test="($currMetricId = $metricId)">
                <xsl:if test="string-length(./@val) > 0">
		           <saxon:assign name="value" select="./@val"/>
                </xsl:if>                   	 
                <xsl:if test="not(string-length(./@val) > 0)">                  
                   <xsl:if test="($aggType = 'SUM')">
	    	          <saxon:assign name="value" select="./@sum"/>
                   </xsl:if>
                   <xsl:if test="($aggType = 'MAX')">
        	          <saxon:assign name="value" select="./@max"/>
                   </xsl:if>
                </xsl:if>                                          
             </xsl:if>                
          </xsl:for-each>               
          <td align="right" border='1' bordercolor='{$cs_bdrcolor}'>
          <xsl:if test="string-length($value) > 0">
             <xsl:value-of select="($value)"/> 
          </xsl:if>
          <xsl:if test="not(string-length($value) > 0)">-</xsl:if>
          </td>
       </xsl:for-each>          
       </tr>
       
       <xsl:variable name="visibleInfosList" select="$infosList/Info[@disp]"/>
       
       <xsl:if test="count($visibleInfosList) > '0'">	        
          <xsl:call-template name="metric_items">
             <xsl:with-param name="infosList" select="$visibleInfosList"/>
             <xsl:with-param name="metrics" select="$metrics"/>
             <xsl:with-param name="depth" select="($depth + 1)"/>
             <xsl:with-param name="indentation" select="concat($indentation,$nbsp,$nbsp,$nbsp,$nbsp,$nbsp)"/>
          </xsl:call-template>       
	   </xsl:if>
	</xsl:template>
	
    <!-- =================  function: getMetricIdForInfo - extracts metric id form Info ============================ -->

    <saxon:function name="results:getMetricIdForInfo">
      <xsl:param name="depth"/>  
      <xsl:param name="info"/>
    
      <xsl:variable name="currdepth" saxon:assignable="yes"  select="$depth"/>
      <xsl:variable name="parentnode" saxon:assignable="yes" select="$info/.."/>
      <saxon:while test="$currdepth &gt; 0">
        <saxon:assign name="currdepth" select="($currdepth)-1"/>
        <saxon:assign name="parentnode" select="$parentnode/.."/>                           
      </saxon:while>
      <saxon:return select="$parentnode/@id"/>    
                    
    </saxon:function>

</xsl:stylesheet>
